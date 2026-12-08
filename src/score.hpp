// Immutable score data. The mixer consumes ready-to-play steps; packs can author them however they like.
#pragma once
#include <array>
#include <vector>

enum class Patch {
  // Core patches
  Pulse, Pluck, Bell, Keys, Pad, Bass, Kick, Snare, Hat, Tom, Sweep,
  // Extended melodic, harmonic, and percussion patches
  Lead, Brass, Flute, Chime, Strings, SubBass, SlapBass, Piano, Organ, Marimba,
  Clap, Crash, Ride, Rim
};
enum class Quantize { Bar, Beat, Now };

struct ScoreNote {
  Patch patch;
  int midi;
  float length, gain, pan, offset;  // length and offset in sixteenths; pan in [-1, 1]
};
using ScoreStep = std::vector<ScoreNote>;

struct Cue {
  const char *title;
  double bpm;
  int syncGroup;  // nonzero only when bar-by-bar harmony matches across cues
  std::vector<ScoreStep> steps;  // one nonempty loop of complete 16-step bars
  // Optional harmonic & transition metadata; defaults preserve legacy behavior.
  int keyRoot = -1;              // pitch class 0..11 (C..B), or -1 if unspecified
  bool minor = false;            // true for minor-mode cues
  bool allowTempoGlide = false;  // allow smooth tempo ramp across syncGroup cues
  float crossfadeSec = 0.0f;     // 0 = choose automatically from harmonic distance
  // Bars per phrase (a power of two dividing the loop), or 0. Bar-quantized exits from this
  // cue then wait for the largest phrase division reached within two bars.
  int phraseBars = 0;
};

struct StageScore {
  std::array<Cue, 3> flight;
  Cue warning, clear;
  std::array<Cue, 4> boss;
};

// Optional pack-level mastering & transition settings.
struct MixProfile {
  float reverbMix = 0.0f;        // stereo diffusion room wet send [0..0.45]
  float delayMix = 0.0f;         // stereo tempo-synced dotted-eighth delay [0..0.30]
  float warmth = 0.0f;           // subtle high-frequency smoothing / analog warmth [0..1]
  bool sustainCatchup = true;    // fade in held chords/pads on mid-bar compatible cuts
  bool bridgeAccent = false;     // subtle cymbal/shimmer glue on chapter & phase shifts
};

struct SfxBank;

struct Soundtrack {
  const char *id, *name;
  Cue title, records, victory, defeat;
  std::array<StageScore, 3> stages;
  const SfxBank *sfx = nullptr;  // optional custom SFX bank; null uses default SFX
  MixProfile mix{};              // optional mastering & transition profile
};
