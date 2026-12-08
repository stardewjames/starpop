#pragma once

#include "audio.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <string_view>

struct SfxLayers {
  AudioT &audio;

  static double hz(double midi) { return 440.0 * std::exp2((midi - 69.0) / 12.0); }

  void sweep(Wave wave, double start, double end, double length, double gain,
             double delay = 0, double pan = 0, double filterHz = 0,
             double partial = -1.0, double ratio = 2.73) const {
    audio.addEffect(wave, start, end, length, gain, delay, pan, 0, 0.0025, filterHz, partial, ratio);
  }
  void note(Wave wave, double pitch, double length, double gain,
            double delay = 0, double pan = 0, double filterHz = 0,
            double partial = -1.0, double ratio = 2.73) const {
    const double freq = hz(pitch);
    sweep(wave, freq, freq, length, gain, delay, pan, filterHz, partial, ratio);
  }
  void dust(double color, double length, double gain, double delay = 0, double pan = 0) const {
    audio.addEffect(Wave::Noise, 1, 1, length, gain, delay, pan, color);
  }
  void run(Wave wave, std::initializer_list<int> pitches, double spacing, double length, double gain,
           double delay = 0, double panStart = 0, double panStep = 0) const {
    double p = panStart;
    for (int pitch : pitches) {
      note(wave, pitch, length, gain, delay, p);
      delay += spacing;
      p += panStep;
    }
  }
  void chord(Wave wave, std::initializer_list<int> pitches, double length, double gain,
             double delay = 0, double spread = 0.012) const {
    int i = 0;
    const int n = int(pitches.size());
    for (int pitch : pitches) {
      const double pan = n > 1 ? ((double(i) / (n - 1)) - 0.5) * 0.65 : 0.0;
      note(wave, pitch, length, gain, delay + i * spread, pan);
      ++i;
    }
  }
  void duck(double amount, double seconds) const { audio.duck(amount, seconds); }
  // Recipe-only. Semitones that carry material written in C major into the playing music's
  // key (a minor key uses its relative major), by the nearer direction; 0 when unkeyed.
  int keyShift() const {
    const Cue *cue = audio.musicCue();
    if (!cue || cue->keyRoot < 0) return 0;
    const int tonic = (cue->keyRoot + (cue->minor ? 3 : 0)) % 12;
    return tonic > 6 ? tonic - 12 : tonic;
  }
};

struct SfxEffect {
  std::string_view name;
  unsigned throttleMs;
  void (*build)(SfxLayers, double);
};

// Reusable SFX bank type: any soundtrack pack can supply a sorted array of SfxEffects
// (complete replacement or partial override — missing names automatically fall back to defaults).
struct SfxBank {
  const SfxEffect *entries;
  std::size_t count;
};

namespace sfx_detail {
using Layers = SfxLayers;
using Effect = SfxEffect;

// Default SFX bank (sorted by name). Used by Sol and as fallback for any future pack.
inline constexpr Effect effects[] = {
    {"bigboom", 380, [](Layers s, double) {
      s.duck(.31, .66);
      s.sweep(Wave::Sine, 132, 39, .61, .26);
      s.sweep(Wave::Triangle, 231, 53, .31, .125, .012);
      s.dust(2900, .36, .23, 0, -.21);
      s.dust(1600, .60, .18, .052, .32);
      s.dust(700, .46, .13, .12, -.38);
    }},
    {"blink", 110, [](Layers s, double) {
      s.dust(5800, .064, .10, 0, -.29);
      s.sweep(Wave::Triangle, 1610, 380, .083, .10, 0, -.18);
      s.sweep(Wave::Sine, 300, 1020, .16, .095, .034, .25);
      s.dust(2350, .105, .045, .035, .32);
    }},
    {"bonk", 95, [](Layers s, double) {
      s.sweep(Wave::Triangle, 247, 82, .145, .22);
      s.dust(1100, .038, .13);
      s.sweep(Wave::Sine, 124, 73, .088, .10, .025);
    }},
    {"boom", 68, [](Layers s, double) {
      s.dust(2600, .061, .15, 0, -.12);
      s.dust(960, .165, .13, .013, .13);
      s.sweep(Wave::Sine, 146, 51, .195, .17);
    }},
    {"chain", 90, [](Layers s, double combo) {
      constexpr int pitches[] = {67, 69, 72, 74, 76, 79, 81, 84};
      const int pitch = pitches[static_cast<int>(std::clamp(combo, 1.0, 8.0)) - 1];
      s.note(Wave::Triangle, pitch, .088, .079, 0, -.17);
      s.note(Wave::Bell, pitch + 7, .16, .066, .037, .20);
    }},
    {"coin", 92, [](Layers s, double) {
      s.note(Wave::Triangle, 76, .046, .055, 0, -.08);
      s.note(Wave::Bell, 83, .125, .068, .038, .12);
    }},
    {"confirm", 105, [](Layers s, double) {
      s.dust(2700, .021, .048);
      s.note(Wave::Triangle, 62, .063, .095);
      s.note(Wave::Triangle, 69, .13, .080, .044);
      s.note(Wave::Sine, 74, .12, .041, .051, .14);
    }},
    {"dice", 44, [](Layers s, double face) {
      s.dust(1600 + 230 * face, .021, .078, 0, -.11);
      s.sweep(Wave::Triangle, 490 + 78 * face, 340 + 25 * face, .038, .070);
      s.dust(1200, .025, .047, .019, .12);
    }},
    {"die", 420, [](Layers s, double) {
      s.duck(.39, .68);
      s.dust(4000, .155, .20);
      s.sweep(Wave::Saw, 375, 85, .35, .115);
      s.sweep(Wave::Sine, 161, 41, .64, .23);
      s.note(Wave::Bell, 66, .44, .085, .11, -.26);
      s.note(Wave::Triangle, 60, .38, .078, .24, .25);
      s.dust(940, .47, .115, .10, .19);
    }},
    {"extend", 290, [](Layers s, double) {
      s.run(Wave::Triangle, {64, 69, 72, 76}, .060, .13, .095);
      s.note(Wave::Sine, 57, .31, .096, .255);
      s.note(Wave::Bell, 81, .43, .12, .255, -.22);
      s.note(Wave::Bell, 88, .32, .076, .289, .24);
    }},
    {"freeze", 260, [](Layers s, double) {
      s.duck(.19, .35);
      s.dust(7100, .27, .11, 0, -.30);
      s.sweep(Wave::Bell, 1870, 480, .40, .122, 0, .26);
      s.sweep(Wave::Sine, 412, 79, .56, .155, .025);
      s.note(Wave::Bell, 88, .28, .058, .14, -.33);
    }},
    {"gate", 175, [](Layers s, double) {
      s.dust(1950, .052, .088);
      s.sweep(Wave::Triangle, 202, 126, .17, .135);
      s.note(Wave::Bell, 76, .205, .105, .044, -.31);
      s.note(Wave::Bell, 69, .27, .10, .109, .31);
    }},
    {"gem", 49, [](Layers s, double) {
      s.sweep(Wave::Sine, 970, 1320, .044, .042);
      s.sweep(Wave::Bell, 1600, 1720, .058, .021, .007, .09);
    }},
    {"graze", 62, [](Layers s, double) {
      s.dust(6100, .029, .054);
      s.sweep(Wave::Sine, 1640, 1080, .027, .022, 0, -.12);
    }},
    {"hit", 46, [](Layers s, double) {
      s.sweep(Wave::Triangle, 403, 182, .046, .096);
      s.dust(2300, .026, .051);
    }},
    {"magnet", 150, [](Layers s, double) {
      s.sweep(Wave::Sine, 71, 187, .32, .127);
      s.sweep(Wave::Triangle, 146, 371, .21, .059, .041, -.18);
      s.sweep(Wave::Sine, 148, 374, .19, .058, .075, .18);
    }},
    {"nope", 135, [](Layers s, double) {
      s.sweep(Wave::Pulse, 204, 167, .064, .072);
      s.sweep(Wave::Triangle, 159, 123, .115, .108, .048);
    }},
    {"note", 32, [](Layers s, double pitch) {
      const double freq = Layers::hz(pitch);
      s.sweep(Wave::Triangle, freq, freq, .205, .147);
      s.sweep(Wave::Bell, freq * 2, freq * 2, .102, .055, .008);
    }},
    {"pause", 105, [](Layers s, double) {
      s.dust(1500, .035, .050);
      s.note(Wave::Triangle, 74, .089, .092);
      s.note(Wave::Sine, 67, .15, .10, .051);
    }},
    {"phase", 300, [](Layers s, double phase) {
      s.duck(.21, .30);
      s.dust(3600 + phase * 410, .115, .13);
      s.sweep(Wave::Sine, 79 + phase * 11, 138 + phase * 18, .235, .175);
      if (phase == 0) {
        s.note(Wave::Bell, 69, .25, .112, .034, -.18);
        s.note(Wave::Bell, 76, .25, .086, .083, .18);
      } else if (phase == 1) {
        s.note(Wave::Triangle, 72, .072, .122, .025, -.22);
        s.note(Wave::Triangle, 72, .072, .100, .077, .20);
        s.note(Wave::Bell, 79, .22, .089, .138);
      } else if (phase == 2) {
        s.note(Wave::Bell, 74, .32, .117, .047, -.24);
        s.note(Wave::Bell, 80, .30, .109, .059, .26);
      } else {
        s.note(Wave::Pulse, 64, .205, .085, .03);
        s.sweep(Wave::Triangle, 660, 1320, .27, .123, .042, -.23);
        s.note(Wave::Bell, 88, .32, .093, .133, .25);
      }
    }},
    {"pop", 73, [](Layers s, double) {
      s.sweep(Wave::Triangle, 330, 795, .057, .099);
      s.dust(4310, .040, .079);
      s.sweep(Wave::Sine, 750, 930, .072, .041, .017, .13);
    }},
    {"power", 190, [](Layers s, double) {
      s.run(Wave::Triangle, {69, 76, 81}, .048, .11, .100);
      s.note(Wave::Bell, 84, .22, .088, .13, .19);
    }},
    {"reflect", 69, [](Layers s, double) {
      s.sweep(Wave::Triangle, 910, 1560, .044, .105, 0, -.12);
      s.sweep(Wave::Bell, 1490, 2350, .075, .063, .017, .26);
    }},
    {"respawn", 250, [](Layers s, double) {
      s.dust(2200, .13, .076);
      s.sweep(Wave::Sine, 109, 221, .24, .129);
      s.note(Wave::Triangle, 64, .12, .094, .043, -.17);
      s.note(Wave::Bell, 69, .24, .098, .106, .18);
      s.note(Wave::Sine, 76, .20, .084, .128);
    }},
    {"resume", 105, [](Layers s, double) {
      s.dust(3100, .024, .044);
      s.note(Wave::Triangle, 67, .066, .089);
      s.note(Wave::Sine, 74, .15, .105, .044);
    }},
    {"select", 40, [](Layers s, double) {
      s.dust(3000, .018, .044);
      s.sweep(Wave::Triangle, 570, 460, .041, .080);
    }},
    {"shatter", 160, [](Layers s, double) {
      s.dust(7400, .17, .16, 0, -.25);
      s.sweep(Wave::Bell, 1867, 720, .23, .128, .011, -.19);
      s.sweep(Wave::Bell, 2696, 1280, .18, .100, .028, .35);
      s.dust(5200, .26, .096, .037, .27);
    }},
    {"shield", 240, [](Layers s, double) {
      s.sweep(Wave::Triangle, 234, 892, .32, .13);
      s.sweep(Wave::Sine, 473, 1771, .28, .09, .017, -.32);
      s.sweep(Wave::Sine, 467, 1788, .27, .084, .033, .32);
      s.note(Wave::Bell, 81, .29, .10, .19);
    }},
    {"shot", 61, [](Layers s, double pilot) {
      if (pilot == 1) {
        s.sweep(Wave::Sine, 690, 935, .053, .045, 0, -.12);
        s.sweep(Wave::Bell, 1130, 1010, .052, .025, .009, .13);
      } else if (pilot == 2) {
        s.sweep(Wave::Pulse, 800, 460, .027, .035);
        s.sweep(Wave::Triangle, 1120, 740, .038, .034, .005);
      } else {
        s.sweep(Wave::Triangle, 540, 320, .048, .051);
        s.dust(2300, .031, .042, 0, -.15);
      }
    }},
    {"start", 200, [](Layers s, double) {
      s.note(Wave::Triangle, 57, .28, .125);
      s.run(Wave::Triangle, {64, 69, 76}, .068, .16, .107, .022);
      s.note(Wave::Bell, 81, .27, .096, .215, .20);
      s.note(Wave::Sine, 69, .23, .082, .215, -.14);
    }},
    {"tick", 35, [](Layers s, double accent) {
      s.dust(accent ? 5000 : 2800, .024, accent ? .126 : .085);
      s.sweep(Wave::Triangle, accent ? 940 : 590, accent ? 732 : 447, .030, accent ? .083 : .058);
    }},
    {"tink", 70, [](Layers s, double) {
      s.sweep(Wave::Bell, 1530, 1440, .091, .10);
      s.dust(4300, .024, .064);
    }},
    {"unfreeze", 190, [](Layers s, double) {
      s.dust(5450, .11, .082, .027, .26);
      s.sweep(Wave::Triangle, 210, 732, .26, .113);
      s.note(Wave::Bell, 76, .25, .09, .102, -.21);
    }},
    {"warn", 850, [](Layers s, double) {
      s.duck(.24, .46);
      for (int i = 0; i < 3; ++i) {
        const double time = i * .34;
        s.sweep(Wave::Pulse, 384, 384, .132, .104, time, -.13);
        s.sweep(Wave::Triangle, 573, i == 2 ? 462 : 523, .155, .118, time + .103, .13);
      }
      s.sweep(Wave::Sine, 115, 59, .27, .12, .68);
    }},
};

inline constexpr SfxBank defaultBank{effects, std::size(effects)};

inline const SfxEffect *findInBank(const SfxBank &bank, std::string_view name, unsigned &indexOut) {
  const SfxEffect *begin = bank.entries;
  const SfxEffect *end = bank.entries + bank.count;
  const SfxEffect *it = std::lower_bound(begin, end, name,
      [](const SfxEffect &e, std::string_view key) { return e.name < key; });
  if (it == end || it->name != name) return nullptr;
  indexOut = static_cast<unsigned>(it - begin);
  return it;
}
}  // namespace sfx_detail

inline void playSfxFromBank(const SfxBank *bank, std::string_view name, double arg = 0) {
  unsigned id = 0;
  const SfxEffect *effect = bank ? sfx_detail::findInBank(*bank, name, id) : nullptr;
  if (!effect) effect = sfx_detail::findInBank(sfx_detail::defaultBank, name, id);
  if (!effect) return;
  Audio.effect(id, effect->throttleMs,
               [build = effect->build, arg](AudioT &audio) { build({audio}, arg); });
}
