#pragma once
#include "score.hpp"
#include <SDL.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>

// Step positions are sixteenths, times in the mixer are sample frames, and
// durations in the synth API are seconds. The SDL stream is interleaved stereo.
enum class Wave { Sine, Triangle, Pulse, Saw, Noise, Bell };

class AudioT {
public:
  struct TransportState {
    const Cue *cue;
    const Cue *pending;
    std::size_t nextStep;
    bool external;
    unsigned subdivisionsLeft;
    std::uint64_t frame;
    std::size_t playlistIndex;
    double loopProgress;
  };

  AudioT() = default;
  AudioT(const AudioT &) = delete;
  AudioT &operator=(const AudioT &) = delete;

  // Controls belong to the game thread. The device lock serializes each
  // control transaction with rendering, including the complete effect recipe.
  void init() {
    if (available()) return;
    SDL_AudioSpec want{}, have{};
    want.freq = 44100;
    want.format = AUDIO_F32SYS;
    want.channels = 2;
    want.samples = 512;
    want.callback = callback;
    want.userdata = this;
    device_ = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (!device_) {
      SDL_Log("audio unavailable: %s", SDL_GetError());
      return;
    }
    reset(have.freq);
    SDL_PauseAudioDevice(device_, 0);
  }

  void shutdown() {
    if (device_) SDL_CloseAudioDevice(device_);
    device_ = 0;
    offline_ = false;
  }

  // Offline controls and mix() run on one thread, without SDL initialization.
  void initOffline(int sampleRate = 44100) {
    if (available()) return;
    reset(std::max(1, sampleRate));
    offline_ = true;
  }

  void mix(float *out, int frames) {
    if (frames <= 0) return;
    if (offline_) render(out, frames);
    else std::fill_n(out, std::size_t(frames) * 2, 0.0f);
  }

  void setMixProfile(const MixProfile &profile) {
    mixDesired_ = profile;
    if (!available()) return;
    DeviceLock lock(device_);
    applyMixProfile(profile, false);
  }

  int activeKeyRoot() const {
    if (!available()) return -1;
    DeviceLock lock(device_);
    return cue_ ? cue_->keyRoot : -1;
  }

  TransportState transport() const {
    if (!available()) return {};
    DeviceLock lock(device_);
    double progress = 0;
    if (playlist_.tracks && cue_ && !request_.cue && subdivision_ > 0) {
      const auto count = cue_->steps.size();
      const auto previous = (nextStep_ ? nextStep_ : count) - 1;
      const double fraction = std::clamp(1.0 - (nextStepFrame_ - double(musicFrame_)) / subdivision_, 0.0, 1.0);
      progress = (previous + fraction) / count;
    }
    return {cue_, request_.cue, nextStep_, external_, subdivisionsLeft_, frame_, playlist_.index, progress};
  }

  // The score owns its immutable cues for as long as they can be active or queued.
  void play(const Cue &cue, Quantize q = Quantize::Bar, bool restart = false) {
    if (!available()) return;
    DeviceLock lock(device_);
    if (playlist_.tracks) {
      playlist_ = {};
      listenGain_.to(1, samples(0.025));
      q = Quantize::Now;
    }
    if (!external_ && cue_ == &cue && !restart) {
      request_ = {};
      return;
    }
    if (request_.cue == &cue && request_.q == q && request_.restart == restart) return;
    request_ = {&cue, q, restart};
    if (!external_ && cue_ && q == Quantize::Bar && cue_->phraseBars > 1) {
      request_.boundary = phraseExit(*cue_);
      request_.phrased = true;
    }
    if (external_ && q != Quantize::Now) {
      if (externalAnchor_) {
        const auto boundary = nextExternalBoundary();
        request_.deadline = boundary.time;
        request_.boundary = boundary.step;
        request_.aligned = boundary.time >= double(musicFrame_);
        // A pulse can refine the estimate, but not extend an exit indefinitely.
        request_.limit = boundary.time + subdivision_ * 4.0;
      } else {
        request_.deadline = request_.limit = double(musicFrame_);
      }
    }
  }

  // The caller owns the track list until normal scene music takes over.
  void listen(const Cue *const *tracks, std::size_t count, std::size_t index, bool repeatOne) {
    if (!available()) return;
    DeviceLock lock(device_);
    playlist_ = {tracks, count, index, repeatOne};
    request_ = {tracks[index], Quantize::Now, true};
    listenGain_.to(1, samples(0.025));
  }

  void holdPlaylist(bool hold) {
    if (!available()) return;
    DeviceLock lock(device_);
    listenGain_.to(hold ? 0.0f : 1.0f, samples(0.025));
  }

  void repeatTrack(bool one) {
    if (!available()) return;
    DeviceLock lock(device_);
    playlist_.repeatOne = one;
  }

  // A pulse supplies precisely one beat, never a free-running clock. In debug
  // fast-forward, several calls before a render only leave the newest beat.
  void pulse(const Cue &cue, int beatIndex, double beatSeconds) {
    if (!available()) return;
    DeviceLock lock(device_);
    if (paused_) return;

    const auto beats = std::int64_t(cue.steps.size() / 4);
    const auto wrapped = std::int64_t(beatIndex) % beats;
    const auto first = std::size_t(wrapped < 0 ? wrapped + beats : wrapped) * 4;
    if (!external_ || cue_ != &cue) {
      const double fadeSec = cue_ ? transitionFadeSeconds(*cue_, cue, false) : 0.03;
      handoffToOutgoing(fadeSec, !keysCloselyRelated(cue_, &cue));
      request_ = {};
      cue_ = &cue;
      external_ = true;
      incomingGain_.value = 0.0f;
      incomingGain_.to(1.0f, samples(0.014));
    } else if (externalAnchor_ && first != (externalFirst_ + 4) % cue.steps.size()) {
      handoffToOutgoing(0.14, false);
    } else {
      music_.cancelDelayed(musicFrame_);
    }

    externalAnchor_ = true;
    externalFirst_ = first;
    externalStart_ = musicFrame_;
    nextStep_ = first;
    nextStepFrame_ = double(musicFrame_);
    subdivision_ = std::max(1.0, beatSeconds * rate_ / 4.0);
    targetSubdivision_ = subdivision_;
    subdivisionsLeft_ = 4;

    if (request_.cue && request_.q != Quantize::Now && double(musicFrame_) <= request_.deadline) {
      if (request_.q == Quantize::Beat || first % 16 == 0) {
        request_.deadline = double(musicFrame_);
        request_.boundary = first;
        request_.aligned = true;
      } else {
        const auto boundary = nextExternalBoundary();
        if (boundary.time <= request_.limit) {
          request_.deadline = boundary.time;
          request_.boundary = boundary.step;
          request_.aligned = true;
        }
      }
    }
  }

  void pause(bool on) {
    if (!available()) return;
    DeviceLock lock(device_);
    if (on == paused_) return;
    paused_ = on;
    pauseGain_.to(on ? 0.25f : 1.0f, samples(on ? 0.065 : 0.11));
    pauseFilter_.to(on ? 0.16f : 1.0f, samples(on ? 0.080 : 0.12));
    // The internal clock still runs under its duck. A paused gameplay clock
    // discards its remaining events instead of playing them on resume.
    if (on && external_) {
      subdivisionsLeft_ = 0;
      externalAnchor_ = false;
      music_.cancelDelayed(musicFrame_);
    }
  }

  void toggleMute() {
    if (!available()) return;
    DeviceLock lock(device_);
    muteRequested_ = !muteRequested_;
    master_.to(muteRequested_ ? 0.0f : 1.0f, samples(0.025));
    if (muteRequested_) effects_.cancelDelayed(frame_);
  }

  bool muted() const { return muteRequested_; }

  template<class Recipe> void effect(unsigned id, unsigned throttleMs, Recipe &&recipe) {
    if (!available() || muteRequested_) return;
    DeviceLock lock(device_);
    if (throttleMs && !admitEffect(id, throttleMs)) return;
    recipe(*this);
  }

  // Recipe-only methods: the effect transaction already holds the device lock.
  void addEffect(Wave wave, double f0, double f1, double dur, double gain,
                 double delay = 0, double pan = 0, double color = 0,
                 double attack = 0.0025, double filterHz = 0,
                 double partial = -1.0, double ratio = 2.73) {
    const double release = std::min(0.020, dur * 0.25);
    const bool bell = wave == Wave::Bell;
    const double part = partial >= 0.0 ? partial : (bell ? 0.43 : 0.0);
    Timbre tone{wave, 1.0, color > 0 ? color : 4400.0, part, ratio, dur * 0.23, 0.5};
    if (filterHz > 0) {
      tone.filterStart = filterHz;
      tone.filterEnd = filterHz * 0.45;
      tone.filterDecay = std::max(0.02, dur * 0.55);
    }
    const Envelope env{std::max(0.001, attack), std::max(0.008, dur * 0.30), 0.12, release};
    addVoice(effects_, frame_, tone, env, f0, f1, std::max(0.004, dur - release), gain, delay * rate_, pan, 0);
  }

  // Recipe-only: the cue the music deck is playing, so effects can follow its key.
  const Cue *musicCue() const { return cue_; }

  void duck(double amount, double seconds) {
    const float gain = float(1.0 - std::clamp(amount, 0.0, 1.0));
    const Frame end = frame_ + samples(seconds);
    if (frame_ >= duckEnd_ || gain < effectDuck_.target) {
      effectDuck_.to(gain, samples(0.015));
      duckEnd_ = end;
    } else if (gain == effectDuck_.target) {
      duckEnd_ = std::max(duckEnd_, end);
    }
  }

private:
  using Frame = std::uint64_t;
  static constexpr double tau = 6.2831853071795864769;
  static constexpr int sineSize = 2048;
  static constexpr std::size_t delayBufSize = 65536;

  struct DeviceLock {
    SDL_AudioDeviceID device;
    explicit DeviceLock(SDL_AudioDeviceID id) : device(id) { if (device) SDL_LockAudioDevice(device); }
    ~DeviceLock() { if (device) SDL_UnlockAudioDevice(device); }
  };

  struct Ramp {
    float value = 1, target = 1, delta = 0;
    int left = 0;
    void set(float v) { value = target = v; delta = 0; left = 0; }
    void to(float gain, int frames) {
      if (frames <= 0) { set(gain); return; }
      if (target == gain && left == 0 && value == gain) return;
      target = gain;
      left = frames;
      delta = (gain - value) / frames;
    }
    float tick() {
      if (left) value = --left ? value + delta : target;
      return value;
    }
  };

  struct Envelope { double attack, decay, sustain, release; };
  struct Timbre {
    Wave wave;
    double level, color = 0;
    double partial = 0, ratio = 1, partialDecay = 0;
    double duty = 0.5;
    // Extended sculpting parameters (default 0 = bypassed for pure legacy patches)
    double filterStart = 0, filterEnd = 0, filterDecay = 0;
    double detune = 0, unison = 0;          // detuned second osc (ratio offset & mix)
    double vibRate = 0, vibDepth = 0, vibDelay = 0;
    double reverbSend = 0, delaySend = 0;
  };
  struct Profile {
    Timbre tone;
    Envelope env;
    int fallbackMidi = 60;
    double bendFrom = 1, bendTo = 1, glide = 0;
  };

  static bool isSustainingPatch(Patch p) {
    return p == Patch::Pad || p == Patch::Strings || p == Patch::Organ ||
           p == Patch::Keys || p == Patch::Piano || p == Patch::Bass || p == Patch::SubBass;
  }

  static Profile profile(Patch patch) {
    // Envelope: attack, decay time constant, sustain level, release (seconds).
    switch (patch) {
      // --- Original 11 patches (preserved faithfully for Sol) ---
      case Patch::Pulse: return {{Wave::Pulse, .78, 0, 0, 1, 0, .36, 0, 0, 0, 0, 0, 0, 0, 0, .20, .12}, {.006, .072, .62, .034}};
      case Patch::Pluck: return {{Wave::Triangle, .94, 0, .31, 2, .038, .5, 0, 0, 0, 0, 0, 0, 0, 0, .22, .16}, {.003, .063, .06, .047}};
      case Patch::Bell:  return {{Wave::Bell, .80, 0, .46, 2.73, .105, .5, 0, 0, 0, 0, 0, 0, 0, 0, .42, .24}, {.004, .155, .13, .083}};
      case Patch::Keys:  return {{Wave::Sine, .96, 0, .33, 2, .082, .5, 0, 0, 0, 0, 0, 0, 0, 0, .26, .12}, {.008, .125, .36, .067}};
      case Patch::Pad:   return {{Wave::Triangle, .78, 0, .36, 1.006, 0, .5, 0, 0, 0, 0, 0, 0, 0, 0, .40, .08}, {.070, .350, .78, .140}};
      case Patch::Bass:  return {{Wave::Triangle, 1., 0, .30, .5, 0, .5, 0, 0, 0, 0, 0, 0, 0, 0, .04, .0}, {.006, .110, .60, .050}};
      case Patch::Kick:  return {{Wave::Sine, 1.14, 0, 0, 1, 0, .5, 0, 0, 0, 0, 0, 0, 0, 0, .02, .0}, {.002, .039, 0., .022}, 32, 2.9, .88, .057};
      case Patch::Snare: return {{Wave::Noise, 1., 4200., .25, 1, .024, .5, 0, 0, 0, 0, 0, 0, 0, 0, .22, .0}, {.002, .038, .02, .035}, 53};
      case Patch::Hat:   return {{Wave::Noise, .90, 11500., 0, 1, 0, .5, 0, 0, 0, 0, 0, 0, 0, 0, .10, .0}, {.001, .018, .01, .018}};
      case Patch::Tom:   return {{Wave::Triangle, .99, 0, 0, 1, 0, .5, 0, 0, 0, 0, 0, 0, 0, 0, .20, .0}, {.003, .067, .04, .037}, 45, 1.7, .92, .063};
      case Patch::Sweep: return {{Wave::Saw, .66, 0, 0, 1, 0, .5, 0, 0, 0, 0, 0, 0, 0, 0, .35, .18}, {.026, .260, .68, .070}, 60, .40, 1.95};

      // --- Extended expressive studio/arcade patches ---
      case Patch::Lead:
        return {{Wave::Pulse, .82, 0, .22, 2.0, .060, .32, 5800., 2900., .16, .0038, .38, 5.4, .0042, .14, .34, .24},
                {.008, .120, .72, .075}};
      case Patch::Brass:
        return {{Wave::Saw, .76, 0, .20, 2.0, .11, .5, 4200., 1750., .19, .0045, .44, 4.9, .0030, .18, .32, .12},
                {.022, .140, .68, .080}};
      case Patch::Flute:
        return {{Wave::Triangle, .92, 0, .24, 2.0, .12, .5, 3600., 2400., .20, .0018, .18, 5.2, .0052, .11, .42, .22},
                {.024, .160, .74, .095}};
      case Patch::Chime:
        return {{Wave::Bell, .78, 0, .50, 3.005, .16, .5, 7800., 3600., .28, .0020, .20, 0, 0, 0, .55, .30},
                {.003, .220, .08, .190}};
      case Patch::Strings:
        return {{Wave::Saw, .56, 0, .14, 2.0, .30, .5, 2200., 1450., .40, .0062, .62, 4.6, .0028, .22, .52, .10},
                {.085, .420, .82, .220}};
      case Patch::SubBass:
        return {{Wave::Saw, .92, 0, .45, 0.5, .18, .5, 1650., 360., .085, 0, 0, 0, 0, 0, .04, .0},
                {.004, .110, .62, .055}};
      case Patch::SlapBass:
        return {{Wave::Saw, .90, 0, .42, 2.0, .042, .5, 3900., 680., .058, 0, 0, 0, 0, 0, .08, .0},
                {.002, .075, .42, .042}};
      case Patch::Piano:
        return {{Wave::Triangle, .94, 0, .42, 2.0, .115, .5, 4400., 1600., .19, .0012, .16, 0, 0, 0, .34, .10},
                {.004, .210, .20, .110}};
      case Patch::Organ:
        return {{Wave::Sine, .86, 0, .46, 2.0, 0, .5, 3200., 2800., .10, .0032, .30, 5.8, .0022, .16, .30, .08},
                {.008, .090, .84, .050}};
      case Patch::Marimba:
        return {{Wave::Sine, .98, 0, .38, 3.98, .028, .5, 3800., 1400., .06, 0, 0, 0, 0, 0, .28, .18},
                {.002, .082, .03, .065}};
      case Patch::Clap:
        return {{Wave::Noise, .88, 3400., .18, 1.0, .016, .5, 3600., 1800., .06, 0, 0, 0, 0, 0, .30, .06},
                {.002, .044, .01, .045}, 64};
      case Patch::Crash:
        return {{Wave::Noise, .66, 10800., .16, 2.76, .18, .5, 11000., 4600., .55, 0, 0, 0, 0, 0, .46, .08},
                {.004, .420, .02, .360}, 79};
      case Patch::Ride:
        return {{Wave::Noise, .58, 11800., .22, 3.12, .065, .5, 11500., 6800., .14, 0, 0, 0, 0, 0, .22, .04},
                {.002, .085, .01, .085}, 86};
      case Patch::Rim:
        return {{Wave::Triangle, .85, 0, .32, 2.4, .010, .5, 3200., 1200., .02, 0, 0, 0, 0, 0, .18, .04},
                {.001, .018, .0, .016}, 76, 1.65, 0.88, .012};
    }
    std::abort();
  }

  struct Voice {
    Frame start, attackEnd, gate, releaseEnd = 0, vibStart = 0;
    int release, glide;
    Wave wave;
    float left, right, duty, ratio;
    float amp = 0, attack, decay, sustain, releaseStep = 0;
    float partial, partialDecay, noiseFilter, noiseLow = 0, last = 0;
    float phase = 0, phase2 = 0, overtonePhase = 0, pitch, pitchMul;
    float detuneMul = 1.0f, unison = 0.0f;
    float filterAlpha = 0.0f, filterTarget = 0.0f, filterDecay = 1.0f;
    float lp1 = 0.0f, lp2 = 0.0f;
    float vibPhase = 0.0f, vibInc = 0.0f, vibDepth = 0.0f, vibEnv = 0.0f;
    float reverbSend = 0.0f, delaySend = 0.0f;

    void retire(Frame now, int frames) {
      const Frame end = now + std::max(1, frames);
      if (!releaseEnd || end < releaseEnd) {
        releaseEnd = end;
        releaseStep = amp / std::max(1, frames);
      }
    }
    float importance(Frame now) const {
      const float strength = now < start ? 0.38f : now < attackEnd && !releaseEnd ?
        std::max(amp, 0.65f) : amp;
      return std::max(left, right) * strength;
    }
  };

  template<std::size_t Capacity> struct Pool {
    std::array<Voice, Capacity> voices;
    std::size_t used = 0;
    float tailL = 0, tailR = 0;

    void clear() { used = 0; tailL = tailR = 0; }
    void cancelDelayed(Frame now) {
      for (std::size_t i = 0; i < used;) {
        if (voices[i].start >= now) voices[i] = voices[--used];
        else ++i;
      }
    }
    void add(const Voice &v, Frame now) {
      if (used < Capacity) {
        voices[used++] = v;
        return;
      }
      auto quietest = voices.begin();
      for (auto it = quietest + 1; it != voices.end(); ++it)
        if (it->importance(now) < quietest->importance(now)) quietest = it;
      if (v.importance(now) < quietest->importance(now)) return;
      tailL += quietest->last * quietest->left;
      tailR += quietest->last * quietest->right;
      *quietest = v;
    }
  };

  // Small fixed-size studio diffusion reverb (4 damped combs + 2 stereo allpasses).
  struct Reverb {
    static constexpr std::array<int, 4> combLenL = {1117, 1361, 1559, 1787};
    static constexpr std::array<int, 4> combLenR = {1153, 1409, 1607, 1831};
    static constexpr std::array<int, 2> apLenL = {227, 349};
    static constexpr std::array<int, 2> apLenR = {251, 373};

    std::array<std::array<float, 1850>, 4> cBufL{}, cBufR{};
    std::array<int, 4> cIdxL{}, cIdxR{};
    std::array<float, 4> cLpL{}, cLpR{};
    std::array<std::array<float, 384>, 2> aBufL{}, aBufR{};
    std::array<int, 2> aIdxL{}, aIdxR{};

    void clear() {
      for (auto &b : cBufL) b.fill(0.0f);
      for (auto &b : cBufR) b.fill(0.0f);
      for (auto &b : aBufL) b.fill(0.0f);
      for (auto &b : aBufR) b.fill(0.0f);
      cIdxL.fill(0); cIdxR.fill(0);
      cLpL.fill(0.0f); cLpR.fill(0.0f);
      aIdxL.fill(0); aIdxR.fill(0);
    }

    void process(float inL, float inR, float &outL, float &outR) {
      const float feedL = (inL * 0.72f + inR * 0.28f) * 0.34f;
      const float feedR = (inR * 0.72f + inL * 0.28f) * 0.34f;
      float sumL = 0.0f, sumR = 0.0f;
      constexpr float fb = 0.77f;
      constexpr float damp = 0.32f;
      for (int c = 0; c < 4; ++c) {
        int iL = cIdxL[c], iR = cIdxR[c];
        float yL = cBufL[c][iL], yR = cBufR[c][iR];
        cLpL[c] = yL * (1.0f - damp) + cLpL[c] * damp;
        cLpR[c] = yR * (1.0f - damp) + cLpR[c] * damp;
        cBufL[c][iL] = feedL + cLpL[c] * fb;
        cBufR[c][iR] = feedR + cLpR[c] * fb;
        if (++iL >= combLenL[c]) iL = 0;
        if (++iR >= combLenR[c]) iR = 0;
        cIdxL[c] = iL; cIdxR[c] = iR;
        sumL += yL;
        sumR += yR;
      }
      for (int a = 0; a < 2; ++a) {
        int iL = aIdxL[a], iR = aIdxR[a];
        float bL = aBufL[a][iL], bR = aBufR[a][iR];
        float oL = -0.5f * sumL + bL;
        float oR = -0.5f * sumR + bR;
        aBufL[a][iL] = sumL + 0.5f * bL;
        aBufR[a][iR] = sumR + 0.5f * bR;
        sumL = oL; sumR = oR;
        if (++iL >= apLenL[a]) iL = 0;
        if (++iR >= apLenR[a]) iR = 0;
        aIdxL[a] = iL; aIdxR[a] = iR;
      }
      outL = sumL;
      outR = sumR;
    }
  };

  // Tempo-synced stereo ping-pong delay (glues melodies and transitions).
  struct StereoDelay {
    std::array<float, delayBufSize> bufL{}, bufR{};
    std::size_t write = 0;
    float lpL = 0.0f, lpR = 0.0f;
    double delayFrames = 14000.0;

    void clear() {
      bufL.fill(0.0f); bufR.fill(0.0f);
      write = 0; lpL = lpR = 0.0f;
    }
    void process(float inL, float inR, double targetFrames, float &outL, float &outR) {
      delayFrames += (targetFrames - delayFrames) * 0.0004;
      const std::size_t tapL = std::clamp<std::size_t>(std::size_t(delayFrames), 512, delayBufSize - 2);
      const std::size_t tapR = std::clamp<std::size_t>(std::size_t(delayFrames * 0.6667), 512, delayBufSize - 2);
      const float rL = bufL[(write + delayBufSize - tapL) & (delayBufSize - 1)];
      const float rR = bufR[(write + delayBufSize - tapR) & (delayBufSize - 1)];
      lpL += (rL - lpL) * 0.24f;
      lpR += (rR - lpR) * 0.24f;
      bufL[write] = inL * 0.85f + lpR * 0.30f;
      bufR[write] = inR * 0.85f + lpL * 0.30f;
      write = (write + 1) & (delayBufSize - 1);
      outL = lpL;
      outR = lpR;
    }
  };

  struct Request {
    const Cue *cue = nullptr;
    Quantize q = Quantize::Bar;
    bool restart = false;
    double deadline = 0, limit = 0;
    std::size_t boundary = 0;
    bool aligned = false, phrased = false;
  };
  struct Boundary { double time; std::size_t step; };
  struct Throttle { Frame until = 0; unsigned id = 0; };
  struct Playlist {
    const Cue *const *tracks = nullptr;
    std::size_t count = 0, index = 0;
    bool repeatOne = false;
  };

  SDL_AudioDeviceID device_ = 0;
  bool offline_ = false, muteRequested_ = false, paused_ = false;
  int rate_ = 44100;
  float tailDecay_ = 0;
  Frame frame_ = 0, musicFrame_ = 0, duckEnd_ = 0;
  Ramp master_, pauseGain_, pauseFilter_, effectDuck_, listenGain_;
  Ramp incomingGain_, outgoingGain_, outgoingFilter_, reverbGain_, delayGain_, warmthGain_;
  MixProfile mix_{}, mixDesired_{};
  std::uint32_t noise_ = 22222;
  std::array<float, sineSize + 1> sineTable_;
  std::array<Throttle, 64> throttles_{};
  Pool<64> music_;
  Pool<48> outgoing_;
  Pool<32> effects_;
  Reverb reverb_;
  StereoDelay delay_;
  float pauseLpL_ = 0, pauseLpR_ = 0;
  float outLpL_ = 0, outLpR_ = 0;
  float warmLpL_ = 0, warmLpR_ = 0;
  float dcInL_ = 0, dcOutL_ = 0, dcInR_ = 0, dcOutR_ = 0;

  const Cue *cue_ = nullptr;
  Request request_;
  Playlist playlist_;
  std::size_t nextStep_ = 0, externalFirst_ = 0;
  double nextStepFrame_ = 0, subdivision_ = 0, targetSubdivision_ = 0;
  int tempoGlideSteps_ = 0;
  Frame externalStart_ = 0;
  unsigned subdivisionsLeft_ = 0;
  bool external_ = false, externalAnchor_ = false;

  bool available() const { return device_ || offline_; }
  int samples(double seconds) const { return std::max(1, int(seconds * rate_ + 0.5)); }
  float cutoffAlpha(double hz) const {
    return float(1.0 - std::exp(-tau * std::clamp(hz / rate_, 0.0005, 0.45)));
  }

  void applyMixProfile(const MixProfile &p, bool immediate) {
    mix_ = p;
    const int ramp = immediate ? 0 : samples(0.14);
    reverbGain_.to(std::clamp(p.reverbMix, 0.0f, 0.45f), ramp);
    delayGain_.to(std::clamp(p.delayMix, 0.0f, 0.30f), ramp);
    warmthGain_.to(std::clamp(p.warmth, 0.0f, 1.0f), ramp);
  }

  void reset(int rate) {
    rate_ = rate;
    frame_ = musicFrame_ = duckEnd_ = 0;
    cue_ = nullptr;
    request_ = {};
    playlist_ = {};
    nextStep_ = externalFirst_ = subdivisionsLeft_ = 0;
    nextStepFrame_ = subdivision_ = targetSubdivision_ = 0;
    tempoGlideSteps_ = 0;
    externalStart_ = 0;
    paused_ = external_ = externalAnchor_ = false;
    master_.set(muteRequested_ ? 0.0f : 1.0f);
    pauseGain_.set(1.0f);
    pauseFilter_.set(1.0f);
    effectDuck_.set(1.0f);
    listenGain_.set(1.0f);
    incomingGain_.set(1.0f);
    outgoingGain_.set(0.0f);
    outgoingFilter_.set(1.0f);
    applyMixProfile(mixDesired_, true);
    music_.clear();
    outgoing_.clear();
    effects_.clear();
    reverb_.clear();
    delay_.clear();
    pauseLpL_ = pauseLpR_ = outLpL_ = outLpR_ = warmLpL_ = warmLpR_ = 0;
    dcInL_ = dcOutL_ = dcInR_ = dcOutR_ = 0;
    throttles_.fill({});
    noise_ = 22222;
    tailDecay_ = float(std::exp(-1.0 / samples(0.0015)));
    for (int i = 0; i < sineSize; ++i) sineTable_[i] = float(std::sin(tau * i / sineSize));
    sineTable_.back() = sineTable_.front();
  }

  bool admitEffect(unsigned id, unsigned ms) {
    auto slot = throttles_.begin();
    for (auto it = slot; it != throttles_.end(); ++it) {
      if (it->until > frame_ && it->id == id) return false;
      if (it->until < slot->until) slot = it;
    }
    *slot = {frame_ + (Frame(ms) * rate_ + 999) / 1000, id};
    return true;
  }

  Boundary nextExternalBoundary() const {
    const std::size_t ahead = request_.q == Quantize::Beat ? 4 : 16 - externalFirst_ % 16;
    return {double(externalStart_) + ahead * subdivision_,
            (externalFirst_ + ahead) % cue_->steps.size()};
  }

  // The step where a bar-quantized exit lands: the end of the longest phrase division
  // (phraseBars, then halves of it) that the internal clock reaches within two bars.
  std::size_t phraseExit(const Cue &cue) const {
    const std::size_t size = cue.steps.size();
    for (std::size_t bars = std::size_t(cue.phraseBars); bars > 1; bars /= 2) {
      const std::size_t span = bars * 16;
      if (size % span) continue;
      const std::size_t wait = (span - nextStep_ % span) % span;
      if (wait <= 32) return (nextStep_ + wait) % size;
    }
    return (nextStep_ + (16 - nextStep_ % 16) % 16) % size;
  }

  // Harmonic circle-of-fifths proximity: 0 = identical/relative/parallel, 1 = dominant/subdominant.
  static int keyDistance(int rootA, bool minorA, int rootB, bool minorB) {
    if (rootA < 0 || rootB < 0) return 3;
    const int relA = (rootA + (minorA ? 3 : 0)) % 12;
    const int relB = (rootB + (minorB ? 3 : 0)) % 12;
    if (rootA == rootB || relA == relB) return 0;  // same tonic, parallel, or relative major/minor
    const int diff = (relB - relA + 12) % 12;
    if (diff == 7 || diff == 5) return 1;          // dominant or subdominant
    if (diff == 2 || diff == 10 || diff == 3 || diff == 9) return 2;
    return 3;
  }

  static bool keysCloselyRelated(const Cue *a, const Cue *b) {
    if (!a || !b) return false;
    if (a->syncGroup && a->syncGroup == b->syncGroup) return true;
    return keyDistance(a->keyRoot, a->minor, b->keyRoot, b->minor) <= 1;
  }

  static double transitionFadeSeconds(const Cue &from, const Cue &to, bool compatible) {
    if (to.crossfadeSec > 0.0f) return double(to.crossfadeSec);
    if (compatible) return 0.42;
    const int dist = keyDistance(from.keyRoot, from.minor, to.keyRoot, to.minor);
    if (dist == 0) return 0.46;
    if (dist == 1) return 0.34;
    if (dist == 2) return 0.24;
    return 0.16;
  }

  // Move currently sounding music voices to the outgoing crossfade deck.
  void handoffToOutgoing(double fadeSeconds, bool muffleOutgoing) {
    music_.cancelDelayed(musicFrame_);
    constexpr float halfPi = 1.5707963267948966f;
    const float prevEq = std::sin(outgoingGain_.value * halfPi);
    float carryL = outgoing_.tailL * prevEq;
    float carryR = outgoing_.tailR * prevEq;
    for (std::size_t i = 0; i < outgoing_.used; ++i) {
      carryL += outgoing_.voices[i].last * outgoing_.voices[i].left * prevEq;
      carryR += outgoing_.voices[i].last * outgoing_.voices[i].right * prevEq;
    }
    outgoing_.clear();
    const int fadeFrames = samples(std::max(0.024, fadeSeconds));
    for (std::size_t i = 0; i < music_.used; ++i) {
      Voice v = music_.voices[i];
      if (v.start >= musicFrame_) continue;
      outgoing_.add(v, musicFrame_);
    }
    outgoing_.tailL = music_.tailL + carryL;
    outgoing_.tailR = music_.tailR + carryR;
    music_.clear();
    outgoingGain_.set(1.0f);
    outgoingGain_.to(0.0f, fadeFrames);
    outgoingFilter_.set(1.0f);
    if (muffleOutgoing) outgoingFilter_.to(0.18f, fadeFrames);
  }

  bool switchDue() const {
    if (!request_.cue) return false;
    if (!cue_ || request_.q == Quantize::Now) return true;
    if (external_) return double(musicFrame_) >= request_.deadline;
    if (request_.phrased) return double(musicFrame_) >= nextStepFrame_ && nextStep_ == request_.boundary;
    return double(musicFrame_) >= nextStepFrame_ && nextStep_ % (request_.q == Quantize::Beat ? 4 : 16) == 0;
  }

  // Catch up any sustaining harmonic chords/pads that started earlier in the current bar
  // when jumping into a compatible cue on a mid-bar beat boundary.
  void catchUpSustains(const Cue &incoming, std::size_t startStep, double unit, double fractional) {
    if (!mix_.sustainCatchup) return;
    const std::size_t offsetInBar = startStep % 16;
    if (offsetInBar == 0) return;
    const std::size_t barStart = startStep - offsetInBar;
    for (std::size_t s = barStart; s < startStep; ++s) {
      const float elapsed = float(startStep - s);
      for (const auto &note : incoming.steps[s]) {
        if (!isSustainingPatch(note.patch)) continue;
        const float remaining = note.length - elapsed;
        if (remaining <= 1.25f) continue;
        Profile p = profile(note.patch);
        p.env.attack = std::max(p.env.attack, 0.055);
        const int midi = note.midi > 0 ? note.midi : p.fallbackMidi;
        const double hz = 440.0 * std::exp2((midi - 69.0) / 12.0);
        addVoice(music_, musicFrame_, p.tone, p.env, hz * p.bendFrom, hz * p.bendTo,
                 remaining * unit, note.gain * 0.85, std::max(0.0, fractional), note.pan, p.glide);
      }
    }
  }

  // Tasteful soft shimmer accent on compatible chapter/phase handoffs if none is scored.
  void addBridgeShimmer(const Cue &incoming, std::size_t startStep, double fractional) {
    if (!mix_.bridgeAccent || !cue_ || cue_ == &incoming) return;
    for (const auto &note : incoming.steps[startStep]) {
      if (note.patch == Patch::Crash || note.patch == Patch::Sweep) return;
    }
    const Profile p = profile(Patch::Crash);
    const double hz = 440.0 * std::exp2((79 - 69.0) / 12.0);
    addVoice(music_, musicFrame_, p.tone, p.env, hz, hz, 0.45, 0.24, std::max(0.0, fractional), 0.14, 0);
  }

  void switchToInternal() {
    const Cue &incoming = *request_.cue;
    const bool tempoMatch = cue_ && std::abs(incoming.bpm - cue_->bpm) < 0.001;
    const bool tempoGlideOk = cue_ && incoming.allowTempoGlide &&
        incoming.bpm / std::max(1.0, cue_->bpm) > 0.72 &&
        incoming.bpm / std::max(1.0, cue_->bpm) < 1.38;
    const bool compatible = cue_ && !request_.restart && request_.q != Quantize::Now &&
        (!external_ || request_.aligned) && incoming.syncGroup && incoming.syncGroup == cue_->syncGroup &&
        (tempoMatch || tempoGlideOk);
    const std::size_t start = compatible ? (external_ ? request_.boundary : nextStep_) % incoming.steps.size() : 0;
    const double boundary = cue_ && !external_ && request_.q != Quantize::Now ? nextStepFrame_ : double(musicFrame_);

    const double fadeSec = cue_ ? (request_.q == Quantize::Now ? 0.045 : transitionFadeSeconds(*cue_, incoming, compatible)) : 0.024;
    const bool muffleOut = cue_ && !compatible && !keysCloselyRelated(cue_, &incoming);
    handoffToOutgoing(fadeSec, muffleOut);

    const double newSub = std::max(1.0, 15.0 * rate_ / incoming.bpm);
    if (compatible && !tempoMatch && subdivision_ > 0) {
      targetSubdivision_ = newSub;
      tempoGlideSteps_ = 16;  // smoothly glide over 1 bar
    } else {
      subdivision_ = targetSubdivision_ = newSub;
      tempoGlideSteps_ = 0;
    }

    if (compatible) {
      incomingGain_.set(1.0f);
      catchUpSustains(incoming, start, subdivision_ / rate_, boundary - double(musicFrame_));
      addBridgeShimmer(incoming, start, boundary - double(musicFrame_));
    } else {
      incomingGain_.set(0.0f);
      incomingGain_.to(1.0f, samples(request_.q == Quantize::Now ? 0.014 : 0.028));
    }

    cue_ = &incoming;
    external_ = externalAnchor_ = false;
    subdivisionsLeft_ = 0;
    nextStep_ = start;
    nextStepFrame_ = boundary;
    request_ = {};
  }

  template<std::size_t Capacity>
  void addVoice(Pool<Capacity> &pool, Frame now, const Timbre &tone, const Envelope &env,
                double f0, double f1, double hold, double gain, double delayFrames, double pan, double glide) {
    if (gain <= 0 || hold <= 0) return;
    const int gate = samples(hold);
    const int attack = std::min(gate, samples(env.attack));
    const double p0 = std::clamp(f0 / rate_, 0.0, 0.45);
    const double p1 = std::clamp(f1 / rate_, 0.0, 0.45);
    const int gliding = p0 != p1 && p0 > 0 && p1 > 0 ? samples(glide > 0 ? glide : hold) : 0;
    const double level = gain * tone.level;
    pan = std::clamp(pan, -1.0, 1.0);
    Voice v{};
    v.start = now + Frame(std::max(0.0, delayFrames) + 0.5);
    v.attackEnd = v.start + attack;
    v.gate = v.start + gate;
    v.release = samples(env.release);
    v.glide = gliding;
    v.wave = tone.wave;
    v.left = float(level * std::sqrt((1.0 - pan) * 0.5));
    v.right = float(level * std::sqrt((1.0 + pan) * 0.5));
    v.duty = float(tone.duty);
    v.ratio = float(tone.ratio);
    v.attack = 1.0f / attack;
    v.decay = float(std::exp(-1.0 / samples(env.decay)));
    v.sustain = float(env.sustain);
    v.partial = float(tone.partial);
    v.partialDecay = tone.partialDecay > 0 ? float(std::exp(-1.0 / samples(tone.partialDecay))) : 1.0f;
    v.noiseFilter = tone.wave == Wave::Noise ? cutoffAlpha(tone.color) : 0.0f;
    v.pitch = float(p0);
    v.pitchMul = gliding ? float(std::pow(p1 / p0, 1.0 / gliding)) : 1.0f;
    v.detuneMul = float(1.0 + tone.detune);
    v.unison = float(tone.unison);
    if (tone.filterStart > 0) {
      v.filterAlpha = cutoffAlpha(tone.filterStart);
      v.filterTarget = cutoffAlpha(tone.filterEnd > 0 ? tone.filterEnd : tone.filterStart);
      v.filterDecay = tone.filterDecay > 0 ? float(std::exp(-1.0 / samples(tone.filterDecay))) : 1.0f;
    }
    if (tone.vibRate > 0 && tone.vibDepth > 0) {
      v.vibStart = v.start + Frame(samples(tone.vibDelay));
      v.vibInc = float(tone.vibRate / rate_);
      v.vibDepth = float(tone.vibDepth);
    }
    v.reverbSend = float(tone.reverbSend);
    v.delaySend = float(tone.delaySend);
    pool.add(v, now);
  }

  void sequence() {
    if (switchDue()) switchToInternal();
    else if (playlist_.tracks && !playlist_.repeatOne && playlist_.count > 1 &&
             nextStep_ == 0 && double(musicFrame_) >= nextStepFrame_) {
      playlist_.index = (playlist_.index + 1) % playlist_.count;
      request_ = {playlist_.tracks[playlist_.index], Quantize::Bar, true};
      switchToInternal();
    }
    if (!cue_ || (external_ && !subdivisionsLeft_) || double(musicFrame_) < nextStepFrame_) return;

    const double unit = subdivision_ / rate_;
    const double fractional = nextStepFrame_ - double(musicFrame_);
    for (const auto &note : cue_->steps[nextStep_]) {
      if (external_ && note.offset >= float(subdivisionsLeft_)) continue;
      const Profile p = profile(note.patch);
      const int midi = note.midi > 0 ? note.midi : p.fallbackMidi;
      const double hz = 440.0 * std::exp2((midi - 69.0) / 12.0);
      addVoice(music_, musicFrame_, p.tone, p.env, hz * p.bendFrom, hz * p.bendTo, note.length * unit,
               note.gain, fractional + std::max(0.0f, note.offset) * subdivision_, note.pan, p.glide);
    }
    if (external_) --subdivisionsLeft_;
    if (++nextStep_ == cue_->steps.size()) nextStep_ = 0;
    if (tempoGlideSteps_ > 0) {
      subdivision_ += (targetSubdivision_ - subdivision_) / tempoGlideSteps_;
      --tempoGlideSteps_;
    }
    nextStepFrame_ += subdivision_;
  }

  float sine(float phase) const {
    const float index = phase * sineSize;
    const int at = int(index);
    return sineTable_[at] + (sineTable_[at + 1] - sineTable_[at]) * (index - at);
  }
  static float wrap(float phase) { return phase < 1.0f ? phase : phase - 1.0f; }
  static float edge(float phase, float pitch) {
    if (phase < pitch) {
      const float t = phase / pitch - 1.0f;
      return -t * t;
    }
    if (phase > 1.0f - pitch) {
      const float t = (phase - 1.0f) / pitch + 1.0f;
      return t * t;
    }
    return 0;
  }

  float rawWave(Wave wave, float phase, float pitch, float duty) const {
    switch (wave) {
      case Wave::Sine:
      case Wave::Bell: return sine(phase);
      case Wave::Triangle: return 1.0f - 4.0f * std::abs(phase - 0.5f);
      case Wave::Pulse:
        return ((phase < duty ? 1.0f : -1.0f) - (2.0f * duty - 1.0f) + edge(phase, pitch)
                - edge(wrap(phase + 1.0f - duty), pitch)) * 0.76f;
      case Wave::Saw: return 2.0f * phase - 1.0f - edge(phase, pitch);
      case Wave::Noise: return 0.0f;
    }
    return 0.0f;
  }

  float oscillator(Voice &v, Frame now) {
    float effPitch = v.pitch;
    if (v.vibDepth > 0 && now >= v.vibStart) {
      v.vibEnv = std::min(1.0f, v.vibEnv + 0.00025f);
      effPitch = std::clamp(v.pitch * (1.0f + sine(v.vibPhase) * v.vibDepth * v.vibEnv), 0.0001f, 0.45f);
      v.vibPhase = wrap(v.vibPhase + v.vibInc);
    }

    float x = 0;
    if (v.wave == Wave::Noise) {
      noise_ ^= noise_ << 13;
      noise_ ^= noise_ >> 17;
      noise_ ^= noise_ << 5;
      v.noiseLow += (float(noise_ >> 8) * (1.0f / 8388608.0f) - 1.0f - v.noiseLow) * v.noiseFilter;
      x = v.noiseLow * 1.65f;
    } else {
      x = rawWave(v.wave, v.phase, effPitch, v.duty);
      if (v.unison > 0) {
        const float p2 = std::min(0.45f, effPitch * v.detuneMul);
        x = (x + rawWave(v.wave, v.phase2, p2, v.duty) * v.unison) / (1.0f + v.unison * 0.65f);
        v.phase2 = wrap(v.phase2 + p2);
      }
    }
    if (v.partial) {
      const float pitch = effPitch * v.ratio;
      if (pitch < 0.49f) {
        x += sine(v.overtonePhase) * v.partial * std::min(1.0f, (0.49f - pitch) * 10.0f);
        v.overtonePhase = wrap(v.overtonePhase + pitch);
      }
      v.partial *= v.partialDecay;
    }
    if (v.filterAlpha > 0) {
      v.lp1 += (x - v.lp1) * v.filterAlpha;
      v.lp2 += (v.lp1 - v.lp2) * v.filterAlpha;
      x = v.lp2;
      v.filterAlpha = v.filterTarget + (v.filterAlpha - v.filterTarget) * v.filterDecay;
    }
    v.phase = wrap(v.phase + effPitch);
    if (v.glide) { --v.glide; v.pitch *= v.pitchMul; }
    return x;
  }

  template<std::size_t Capacity>
  void mixPool(Pool<Capacity> &pool, Frame now, float &left, float &right,
               float *revL = nullptr, float *revR = nullptr,
               float *delL = nullptr, float *delR = nullptr) {
    left = pool.tailL;
    right = pool.tailR;
    pool.tailL = std::abs(left) < 0.00001f ? 0.0f : left * tailDecay_;
    pool.tailR = std::abs(right) < 0.00001f ? 0.0f : right * tailDecay_;
    for (std::size_t i = 0; i < pool.used;) {
      Voice &v = pool.voices[i];
      if (now < v.start) { ++i; continue; }
      if (!v.releaseEnd && now >= v.gate) v.retire(now, v.release);
      if (v.releaseEnd && now >= v.releaseEnd) {
        v = pool.voices[--pool.used];
        continue;
      }
      if (v.releaseEnd) v.amp = std::max(0.0f, v.amp - v.releaseStep);
      else if (now < v.attackEnd) v.amp += v.attack;
      else v.amp = v.sustain + (v.amp - v.sustain) * v.decay;

      v.last = oscillator(v, now) * v.amp;
      const float vl = v.last * v.left;
      const float vr = v.last * v.right;
      left += vl;
      right += vr;
      if (revL && v.reverbSend > 0) { *revL += vl * v.reverbSend; *revR += vr * v.reverbSend; }
      if (delL && v.delaySend > 0)  { *delL += vl * v.delaySend;  *delR += vr * v.delaySend; }
      ++i;
    }
  }

  static float limit(float x) {
    const float over = std::abs(x) - 0.78f;
    return over <= 0.0f ? x : std::copysign(0.78f + 0.22f * over / (0.22f + over), x);
  }

  void render(float *out, int frames) {
    constexpr float halfPi = 1.5707963267948966f;
    for (int i = 0; i < frames; ++i, ++frame_) {
      if (duckEnd_ && frame_ >= duckEnd_) {
        effectDuck_.to(1.0f, samples(0.16));
        duckEnd_ = 0;
      }
      float ml = 0, mr = 0, fl = 0, fr = 0;
      const float listen = listenGain_.tick();
      const float revAmt = reverbGain_.tick();
      const float delAmt = delayGain_.tick();
      const float warmAmt = warmthGain_.tick();
      const float pFilt = pauseFilter_.tick();

      if (listen > 0) {
        sequence();
        float dryL = 0, dryR = 0, revInL = 0, revInR = 0, delInL = 0, delInR = 0;
        const bool wantRev = revAmt > 0.0005f;
        const bool wantDel = delAmt > 0.0005f;
        mixPool(music_, musicFrame_, dryL, dryR,
                wantRev ? &revInL : nullptr, wantRev ? &revInR : nullptr,
                wantDel ? &delInL : nullptr, wantDel ? &delInR : nullptr);

        const float inG = std::sin(incomingGain_.tick() * halfPi);
        dryL *= inG; dryR *= inG;
        revInL *= inG; revInR *= inG;
        delInL *= inG; delInR *= inG;

        const float outG = outgoingGain_.tick();
        const float outF = outgoingFilter_.tick();
        if (outgoing_.used > 0 || std::abs(outgoing_.tailL) > 0.00001f || std::abs(outgoing_.tailR) > 0.00001f) {
          if (outG <= 0.0001f) {
            outgoing_.clear();
          } else {
            float oL = 0, oR = 0, oRevL = 0, oRevR = 0;
            mixPool(outgoing_, musicFrame_, oL, oR,
                    wantRev ? &oRevL : nullptr, wantRev ? &oRevR : nullptr);
            if (outF < 0.999f) {
              outLpL_ += (oL - outLpL_) * outF;
              outLpR_ += (oR - outLpR_) * outF;
              oL = outLpL_; oR = outLpR_;
            } else {
              outLpL_ = oL; outLpR_ = oR;
            }
            const float eqOut = std::sin(outG * halfPi);
            dryL += oL * eqOut;
            dryR += oR * eqOut;
            revInL += oRevL * eqOut;
            revInR += oRevR * eqOut;
          }
        }

        ml = dryL;
        mr = dryR;
        if (wantDel) {
          const double dottedEighth = std::clamp(subdivision_ > 0 ? subdivision_ * 3.0 : rate_ * 0.32,
                                                 rate_ * 0.14, rate_ * 0.55);
          float dL = 0, dR = 0;
          delay_.process(delInL, delInR, dottedEighth, dL, dR);
          ml += dL * delAmt;
          mr += dR * delAmt;
          if (wantRev) { revInL += dL * delAmt * 0.45f; revInR += dR * delAmt * 0.45f; }
        }
        if (wantRev) {
          float rL = 0, rR = 0;
          reverb_.process(revInL, revInR, rL, rR);
          ml += rL * revAmt;
          mr += rR * revAmt;
        }
        if (warmAmt > 0.001f) {
          const float a = 1.0f - warmAmt * 0.38f;
          warmLpL_ += (ml - warmLpL_) * a;
          warmLpR_ += (mr - warmLpR_) * a;
          ml = warmLpL_;
          mr = warmLpR_;
        }
        if (pFilt < 0.999f) {
          pauseLpL_ += (ml - pauseLpL_) * pFilt;
          pauseLpR_ += (mr - pauseLpR_) * pFilt;
          ml = pauseLpL_;
          mr = pauseLpR_;
        } else {
          pauseLpL_ = ml;
          pauseLpR_ = mr;
        }
        ++musicFrame_;
      }

      mixPool(effects_, frame_, fl, fr);
      const float music = 0.84f * pauseGain_.tick() * effectDuck_.tick() * listen;
      const float master = master_.tick();
      // Subtle DC blocker keeps low-end crisp and prevents offset drift across long sessions.
      const float rawL = ml * music + fl * 0.78f;
      const float rawR = mr * music + fr * 0.78f;
      dcOutL_ = rawL - dcInL_ + 0.995f * dcOutL_; dcInL_ = rawL;
      dcOutR_ = rawR - dcInR_ + 0.995f * dcOutR_; dcInR_ = rawR;
      *out++ = limit(dcOutL_) * master;
      *out++ = limit(dcOutR_) * master;
    }
  }

  static void SDLCALL callback(void *self, Uint8 *stream, int bytes) {
    static_cast<AudioT *>(self)->render(reinterpret_cast<float *>(stream), bytes / int(2 * sizeof(float)));
  }
};

inline AudioT Audio;
