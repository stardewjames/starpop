// Reusable expressive music composition toolkit for STARPOP PANIC! soundtracks.
// Any soundtrack pack can use these helpers (or construct score.hpp Cues directly).
#pragma once
#include "score.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace composer {

struct Chord {
  int bass;                    // Root MIDI note (typically 33..52)
  std::array<int, 4> keys;     // 4-note voicing in middle register (typically 53..74)
};

using Progression = std::vector<Chord>;

enum class BassMode { Octave, Walking, Funk, Driving, Pedal, Stride };
enum class ArpMode { Up, Down, UpDown, Sparkle, Offbeat };

// Bit 0 (0x0001) = step 0 (beat 1), bit 4 (0x0010) = step 4 (beat 2), etc.
struct Style {
  uint16_t kick = 0, kickAlt = 0;
  uint16_t snare = 0, snareAlt = 0;
  uint16_t clap = 0;
  uint16_t hat = 0, openHat = 0;
  uint16_t ride = 0, rim = 0;

  uint16_t bassMask = 0, bassAlt = 0;
  Patch bassPatch = Patch::SubBass;
  BassMode bassMode = BassMode::Octave;
  float bassGain = 0.65f;

  uint16_t compMask = 0, compAlt = 0;
  Patch compPatch = Patch::Piano;
  float compGain = 0.24f;
  float compLen = 2.6f;
  float compStrum = 0.03f;

  Patch padPatch = Patch::Strings;
  float padGain = 0.0f;        // >0 adds a smooth bar-long harmonic pad bed
  bool padBSectionLift = true; // boosts pad presence in bars 8..15

  uint16_t arpMask = 0;
  Patch arpPatch = Patch::Chime;
  ArpMode arpMode = ArpMode::UpDown;
  float arpGain = 0.22f;
  bool arpBSectionOnly = false;

  float drumGain = 0.65f;
  float swing = 0.0f;          // offset in sixteenths on offbeat eighths (steps 2,6,10,14)
  bool crashOnSection = true;  // shimmering crash on bar 0 and bar 8
  bool tomFills = true;        // musical turnaround fills on bars 3, 7, 11, 15
  bool warningMode = false;    // ominous sweep turnarounds instead of upbeat fills
};

struct VoiceLine {
  Patch patch = Patch::Lead;
  float gain = 0.72f;
  float pan = -0.06f;
  int baseOctaveMidi = 72;     // C5 by default
  std::vector<std::string_view> bars{};
};

inline float swingOffset(const Style &s, int step) {
  return (step % 4 == 2) ? s.swing : 0.0f;
}

// Parse one bar of tracker tokens into Cue steps.
// Supports 8 tokens/bar (eighth-note grid) or 16 tokens/bar (sixteenth-note grid).
// Tokens: [+/-octave]Note[#|b][!|?|^], '.' rest, '~' tie.
inline void addLineBar(Cue &cue, std::string_view text, int bar, const Style &style,
                       Patch patch, float gain, float pan, int baseMidi) {
  if (text.empty()) return;
  std::vector<std::string_view> tokens;
  tokens.reserve(16);
  while (!text.empty()) {
    while (!text.empty() && text.front() == ' ') text.remove_prefix(1);
    if (text.empty()) break;
    auto end = text.find(' ');
    tokens.push_back(text.substr(0, end));
    text = (end == std::string_view::npos) ? std::string_view{} : text.substr(end + 1);
  }
  if (tokens.empty()) return;

  const int count = int(tokens.size());
  const int stepWidth = (count <= 8) ? 2 : 1;
  const int limit = std::min(count, 16 / stepWidth);
  constexpr int semitone[7] = {9, 11, 0, 2, 4, 5, 7};  // A..G

  for (int i = 0; i < limit; ++i) {
    auto tok = tokens[i];
    if (tok.empty() || tok == "." || tok == "~") continue;

    float velScale = 1.0f;
    float gateScale = 1.0f;
    while (!tok.empty() && (tok.back() == '!' || tok.back() == '?' || tok.back() == '^')) {
      if (tok.back() == '!') velScale *= 1.16f;
      else if (tok.back() == '?') velScale *= 0.72f;
      else if (tok.back() == '^') gateScale *= 0.48f;
      tok.remove_suffix(1);
    }
    if (tok.empty()) continue;

    int note = baseMidi;
    while (!tok.empty() && (tok.front() == '+' || tok.front() == '-')) {
      note += (tok.front() == '+') ? 12 : -12;
      tok.remove_prefix(1);
    }
    if (tok.empty() || tok.front() < 'A' || tok.front() > 'G') continue;
    note += semitone[tok.front() - 'A'];
    if (tok.size() > 1) {
      if (tok[1] == '#') note += 1;
      else if (tok[1] == 'b') note -= 1;
    }

    int end = i + 1;
    while (end < limit && tokens[end] == "~") ++end;
    const int st = i * stepWidth;
    const float baseGate = (patch == Patch::Bell || patch == Patch::Chime ||
                            patch == Patch::Pluck || patch == Patch::Marimba) ? 0.80f : 0.91f;
    const float phraseWeight = (st % 8 == 0) ? 1.0f : (st % 4 == 0) ? 0.94f : 0.86f;
    const float len = std::max(0.45f, float((end - i) * stepWidth) * baseGate * gateScale);
    cue.steps[bar * 16 + st].push_back({
        patch, note, len, gain * velScale * phraseWeight, pan, swingOffset(style, st)
    });
  }
}

inline int walkingBassNote(const Chord &cur, const Chord &next, int st) {
  if (st == 0) return cur.bass;
  if (st < 8) {
    // Move cleanly through the chord's 3rd or 5th
    const int third = cur.keys[1] - 12;
    return (third > cur.bass && third < cur.bass + 7) ? third : cur.bass + 7;
  }
  if (st < 12) return cur.bass + 7;
  // Chromatic or scalar leading tone into next bar's bass root!
  const int diff = next.bass - cur.bass;
  if (diff > 0) return next.bass - 1;
  if (diff < 0) return next.bass + 1;
  return cur.bass + 5;
}

inline Cue buildCue(const char *title, double bpm, int syncGroup, int keyRoot, bool minor,
                    const Progression &harmony, const Style &style,
                    const VoiceLine &lead, const VoiceLine &counter = {},
                    const VoiceLine &extra = {}, int bars = 16,
                    bool allowTempoGlide = false, float crossfadeSec = 0.0f) {
  Cue cue{title, bpm, syncGroup, std::vector<ScoreStep>(std::size_t(bars) * 16),
          keyRoot, minor, allowTempoGlide, crossfadeSec};
  const int hCount = std::max(1, int(harmony.size()));

  for (int bar = 0; bar < bars; ++bar) {
    const Chord &h = harmony[bar % hCount];
    const Chord &next = harmony[(bar + 1) % hCount];
    const bool alt = (bar % 2) == 1;
    const bool bSection = (bars >= 16 && bar >= 8);
    const bool smallFill = (bar % 4 == 3) && (bar != bars - 1);
    const bool bigFill = (bar == bars - 1) || (bars >= 16 && bar == 7);

    // Subtle orchestral pad bed (with gentle B-section blossom)
    if (style.padGain > 0.0f) {
      const float pGain = style.padGain * (bSection && style.padBSectionLift ? 1.18f : 0.92f);
      auto &slot0 = cue.steps[bar * 16];
      for (int i = 0; i < 4; ++i) {
        slot0.push_back({style.padPatch, h.keys[i], 15.8f, pGain * (i == 0 ? 0.95f : 0.85f),
                         (i - 1.5f) * 0.34f, 0.0f});
      }
    }

    // Section-downbeat crash shimmer
    if (style.crashOnSection && style.drumGain > 0.05f && (bar == 0 || (bars >= 16 && bar == 8))) {
      cue.steps[bar * 16].push_back({Patch::Crash, 79, 8.0f, style.drumGain * 0.42f, 0.16f, 0.0f});
    }

    for (int st = 0; st < 16; ++st) {
      auto &slot = cue.steps[bar * 16 + st];
      auto add = [&](Patch p, int midi, float len, float gain, float pan = 0.0f, float extraDelay = 0.0f) {
        if (gain <= 0.001f) return;
        slot.push_back({p, midi, len, gain, pan, swingOffset(style, st) + extraDelay});
      };

      const uint16_t bit = uint16_t(1u << st);
      const float dG = style.drumGain * (bSection ? 1.06f : 1.0f);

      // --- Drums ---
      const uint16_t kMask = alt ? style.kickAlt : style.kick;
      const uint16_t sMask = alt ? style.snareAlt : style.snare;
      if (kMask & bit) add(Patch::Kick, 32, 2.3f, dG * (st % 4 == 0 ? 0.96f : 0.72f));
      if (sMask & bit) add(Patch::Snare, 53, 1.8f, dG * (st % 4 == 0 ? 0.80f : 0.46f), -0.08f);
      if (style.clap & bit) add(Patch::Clap, 64, 1.6f, dG * (bSection ? 0.62f : 0.48f), 0.12f);
      if (style.openHat & bit) {
        add(Patch::Hat, 46, 2.6f, dG * 0.44f, 0.34f);
      } else if (style.hat & bit) {
        add(Patch::Hat, 42, (st % 4 == 2) ? 0.85f : 0.45f,
            dG * ((st % 4 == 0) ? 0.36f : (st % 4 == 2) ? 0.52f : 0.28f),
            (st % 4 == 2) ? 0.30f : -0.28f);
      }
      if (style.ride & bit) {
        const float rBoost = bSection ? 1.15f : 0.90f;
        add(Patch::Ride, 86, (st % 4 == 0) ? 2.4f : 1.3f, dG * 0.46f * rBoost, 0.32f);
      }
      if (style.rim & bit) add(Patch::Rim, 76, 0.7f, dG * 0.50f, -0.22f);

      // Turnaround fills into bar 4 / 8 / 12 / 16
      if (style.warningMode && (smallFill || bigFill) && (st == 12 || st == 14)) {
        add(Patch::Sweep, st == 12 ? 48 : 55, 3.6f, 0.28f, st == 12 ? -0.35f : 0.35f);
      } else if (style.tomFills && dG > 0.1f) {
        if (bigFill && (st == 12 || st == 13 || st == 14 || st == 15)) {
          constexpr int pitches[4] = {52, 49, 46, 42};
          add(Patch::Tom, pitches[st - 12], 1.5f, dG * 0.64f, -0.36f + (st - 12) * 0.24f);
        } else if (smallFill && (st == 14 || st == 15)) {
          add(Patch::Tom, st == 14 ? 49 : 44, 1.5f, dG * 0.56f, st == 14 ? -0.28f : 0.26f);
        }
      }

      // --- Bass ---
      const uint16_t bMask = alt ? style.bassAlt : style.bassMask;
      if (bMask & bit) {
        int bn = h.bass;
        float bLen = 1.9f;
        float bVel = style.bassGain * (st % 4 == 0 ? 1.0f : 0.80f);
        switch (style.bassMode) {
          case BassMode::Octave:
            if (st % 4 == 2) bn = h.bass + 12;
            else if (st >= 12 && (smallFill || bigFill)) bn = next.bass + (st == 14 ? 12 : 0);
            else if (st == 12) bn = h.bass + 7;
            bLen = (st % 4 == 0) ? 2.4f : 1.35f;
            break;
          case BassMode::Walking:
            bn = walkingBassNote(h, next, st);
            bLen = 3.5f;
            bVel = style.bassGain * (st % 8 == 0 ? 1.0f : 0.88f);
            break;
          case BassMode::Funk:
            if (st == 2 || st == 6 || st == 11 || st == 14) bn = h.bass + 12;
            else if (st == 10) bn = h.bass + 7;
            else if (st == 15) bn = next.bass - 1;
            bLen = (st % 4 == 0) ? 1.8f : 1.05f;
            break;
          case BassMode::Driving:
            if (st % 2 == 1) bn = h.bass + 12;
            if ((smallFill || bigFill) && st >= 14) bn = next.bass + (st == 15 ? 12 : 0);
            bLen = 1.15f;
            bVel = style.bassGain * (st % 4 == 0 ? 1.0f : 0.74f);
            break;
          case BassMode::Pedal:
            bn = h.bass;
            bLen = 5.4f;
            bVel = style.bassGain;
            break;
          case BassMode::Stride:
            if (st % 8 == 4) { bn = h.bass + 7; bLen = 2.0f; }
            else { bn = h.bass; bLen = 2.6f; }
            break;
        }
        add(style.bassPatch, bn, bLen, bVel, 0.0f);
      }

      // --- Chord Comping ---
      const uint16_t cMask = alt ? style.compAlt : style.compMask;
      if ((cMask & bit) && style.compGain > 0.001f) {
        const float cVel = style.compGain * (st % 4 == 0 ? 1.0f : 0.78f);
        for (int i = 0; i < 4; ++i) {
          add(style.compPatch, h.keys[i], style.compLen,
              cVel * (i == 0 ? 0.95f : 0.86f), (i - 1.5f) * 0.28f, i * style.compStrum);
        }
      }

      // --- Arpeggio / Sparkle Layer ---
      if ((style.arpMask & bit) && style.arpGain > 0.001f && (!style.arpBSectionOnly || bSection)) {
        int idx = 0;
        switch (style.arpMode) {
          case ArpMode::Up:      idx = (st / 2 + bar) % 4; break;
          case ArpMode::Down:    idx = (3 - (st / 2) % 4 + 4) % 4; break;
          case ArpMode::UpDown:  {
            static constexpr int seq[6] = {0, 1, 2, 3, 2, 1};
            idx = seq[(st + bar * 2) % 6];
            break;
          }
          case ArpMode::Sparkle: idx = ((st * 3 + bar) % 4); break;
          case ArpMode::Offbeat: idx = ((st / 4 + bar) % 4); break;
        }
        const int arpMidi = h.keys[idx] + ((idx < 2 || style.arpMode == ArpMode::Sparkle) ? 12 : 0);
        const float aPan = (idx % 2 == 0) ? -0.44f : 0.44f;
        add(style.arpPatch, arpMidi, 1.55f, style.arpGain * (st % 4 == 0 ? 1.0f : 0.80f), aPan);
      }
    }

    // --- Expressive Melody / Countermelody / Extra Lines ---
    if (!lead.bars.empty()) {
      addLineBar(cue, lead.bars[bar % int(lead.bars.size())], bar, style,
                 lead.patch, lead.gain, lead.pan, lead.baseOctaveMidi);
    }
    if (!counter.bars.empty()) {
      addLineBar(cue, counter.bars[bar % int(counter.bars.size())], bar, style,
                 counter.patch, counter.gain, counter.pan, counter.baseOctaveMidi);
    }
    if (!extra.bars.empty()) {
      addLineBar(cue, extra.bars[bar % int(extra.bars.size())], bar, style,
                 extra.patch, extra.gain, extra.pan, extra.baseOctaveMidi);
    }
  }
  return cue;
}

}  // namespace composer
