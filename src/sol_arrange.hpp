// Tracker notation and accompaniment used by Sol, not by the transport.
#pragma once
#include "score.hpp"
#include <cstdint>
#include <string_view>

namespace sol {
struct Chord { int bass; std::array<int, 4> keys; };
using Harmony = std::array<Chord, 8>;
using Phrase = std::array<std::string_view, 8>;

// Each mask is one bar, rightmost bit = first sixteenth. Alternates can answer every other bar.
struct Groove {
  uint16_t kick, kickAlt, snare, hat, bass, bassAlt, chord, arp;
  Patch comp;
  float swing, bassLevel, drumLevel;
  bool sparseBass = false, warning = false;
};
inline constexpr Groove
    lounge{0x0101, 0x0801, 0x0010, 0x4444, 0x1141, 0x4141, 0x0101, 0x1010, Patch::Keys, .14f, .47f, .38f, true},
    bubble{0x0901, 0x4101, 0x1010, 0x4545, 0x4545, 0x5145, 0x4444, 0x2222, Patch::Pluck, .06f, .66f, .65f},
    sugar {0x1111, 0x5111, 0x1010, 0x5555, 0x4545, 0x5545, 0x4444, 0xaaaa, Patch::Keys, .08f, .76f, .82f},
    funk  {0x0941, 0x4901, 0x1010, 0x5555, 0xa245, 0x4a45, 0x4244, 0x1002, Patch::Keys, .26f, .73f, .63f},
    swing {0x0101, 0x4101, 0x1010, 0x4545, 0x1111, 0x5111, 0x4104, 0x0404, Patch::Keys, .52f, .61f, .53f},
    air   {0x0101, 0x0401, 0x1000, 0x4444, 0x0101, 0x4101, 0x0101, 0x5555, Patch::Pad, .08f, .51f, .43f, true},
    glass {0x0101, 0x8101, 0x1010, 0x4444, 0x4445, 0x5445, 0x0001, 0x5555, Patch::Pad, .00f, .65f, .62f},
    drive {0x1111, 0x1191, 0x1010, 0x5555, 0x4444, 0x5454, 0x0101, 0xaaaa, Patch::Pad, .00f, .82f, .79f},
    crush {0x1129, 0x4341, 0x1010, 0x5555, 0x53c5, 0x57a5, 0x1041, 0xaaaa, Patch::Pulse, .03f, .91f, .88f},
    march {0x0101, 0x1101, 0x1110, 0x4444, 0x1101, 0x4101, 0x0101, 0x2120, Patch::Pad, .00f, .70f, .65f},
    breakbeat{0x0149, 0x4249, 0x1210, 0x5555, 0x6945, 0x1b45, 0x4141, 0x2aa0, Patch::Keys, .16f, .82f, .84f},
    sprint{0x1111, 0x5111, 0x1010, 0xdddd, 0x5555, 0x55d5, 0x4444, 0xaaaa, Patch::Pulse, .00f, .94f, .91f},
    omen  {0x0001, 0x0101, 0x0000, 0x0000, 0x0101, 0x0101, 0x0001, 0x0000, Patch::Pad, .00f, .55f, .58f, true, true},
    coda  {0x0101, 0x0901, 0x1010, 0x4444, 0x1101, 0x4101, 0x0101, 0x1010, Patch::Keys, .08f, .55f, .55f};

inline float lilt(const Groove &g, int step) { return step % 4 == 2 ? g.swing : 0; }

// Eight tokens per bar; C..B = octave 5 by default, '#'/'b' = accidental,
// '+/-' = octave displacement, '.' = rest, '~' = tie from the preceding note.
inline void line(Cue &cue, std::string_view text, int bar, const Groove &g, Patch patch,
                 float gain, float pan, int transpose = 0) {
  std::array<std::string_view, 8> slots{};
  for (auto &slot : slots) {
    if (text.empty()) break;
    auto end = text.find(' ');
    slot = text.substr(0, end);
    text = end == text.npos ? std::string_view{} : text.substr(end + 1);
  }
  constexpr int semitone[] = {9, 11, 0, 2, 4, 5, 7};  // A..G
  for (int i = 0; i < 8; i++) {
    auto token = slots[i];
    if (token.empty() || token == "." || token == "~") continue;
    int note = 72 + transpose;
    while (token.front() == '+' || token.front() == '-') {
      note += token.front() == '+' ? 12 : -12;
      token.remove_prefix(1);
    }
    note += semitone[token.front() - 'A'];
    if (token.size() > 1) note += token.back() == '#' ? 1 : -1;
    int end = i + 1;
    while (end < 8 && slots[end] == "~") ++end;
    const int st = i * 2;
    const float gate = patch == Patch::Bell || patch == Patch::Pluck ? 0.76f : 0.89f;
    cue.steps[bar * 16 + st].push_back({patch, note, (end - i) * 2 * gate, gain * (i % 4 ? .87f : 1), pan, lilt(g, st)});
  }
}

struct Lead { Patch patch; Phrase notes; };

inline Cue arrange(const char *title, double bpm, int sync, const Harmony &harmony, const Groove &g,
                   Lead lead, const Phrase &answer = {}, int bars = 8) {
  Cue cue{title, bpm, sync, std::vector<ScoreStep>(bars * 16)};
  for (int bar = 0; bar < bars; ++bar) {
    const Chord &h = harmony[bar];
    const bool alternate = bar % 2;
    const bool fill = bar % 4 == 3;
    const bool restrained = g.warning;
    for (int st = 0; st < 16; ++st) {
      auto &slot = cue.steps[bar * 16 + st];
      auto add = [&](Patch p, int n, float len, float gain, float pan = 0, float delay = 0) {
        slot.push_back({p, n, len, gain, pan, lilt(g, st) + delay});
      };
      const uint16_t bit = uint16_t(1u << st);
      if ((alternate ? g.kickAlt : g.kick) & bit) add(Patch::Kick, 0, 2.2f, g.drumLevel * (st % 4 ? .7f : 1));
      if (g.snare & bit) add(Patch::Snare, 38, 1.75f, g.drumLevel * (st % 4 ? .42f : .82f), -.07f);
      if (g.hat & bit) add(Patch::Hat, 42, st % 4 == 2 ? 1.18f : .48f, g.drumLevel * (st % 4 ? .62f : .39f), st % 4 == 2 ? .37f : -.33f);
      if (fill && (st == 14 || st == 15)) {
        if (restrained) add(Patch::Sweep, 45, 3, .31f, st == 14 ? -.42f : .42f);
        else add(Patch::Tom, st == 14 ? 48 : 43, 1.6f, g.drumLevel * .68f, st == 14 ? -.38f : .24f);
      }
      if ((alternate ? g.bassAlt : g.bass) & bit) {
        const bool sparse = g.sparseBass;
        int n = h.bass + (!sparse && st % 4 == 2 ? 12 : !sparse && st >= 12 && !fill ? 7 : 0);
        if (fill && st >= 14 && !sparse) n = harmony[(bar + 1) % bars].bass + 12;
        add(Patch::Bass, n, sparse ? 4.8f : st % 4 == 0 ? 2.6f : 1.45f, g.bassLevel * (st % 4 ? .78f : 1));
      }
      if (g.chord & bit) {
        float len = g.comp == Patch::Pad ? (g.chord == 1 ? 15.9f : 7.7f) : (st % 4 ? 1.4f : 3.1f);
        for (int i = 0; i < 4; ++i)
          add(g.comp, h.keys[i], len, (i == 0 ? .25f : .22f) * (st % 4 ? .72f : 1), (i - 1.5f) * .30f, g.comp == Patch::Keys ? i * .035f : 0);
      }
      if (g.arp & bit) {
        const int idx = ((bar % 4 >= 2 ? 15 - st : st) / 2 + bar) % 4;
        add(g.comp == Patch::Pad ? Patch::Bell : Patch::Pluck, h.keys[idx] + (idx < 3 ? 12 : 0),
            1.75f, (st % 4 ? .23f : .31f), idx % 2 ? .51f : -.49f);
      }
      if (!restrained && (bar == 0 || bar == 4) && st == 0 && g.drumLevel >= .78f)
        add(Patch::Sweep, 60, 6.5f, g.drumLevel * .42f, .13f);
    }
    line(cue, lead.notes[bar], bar, g, lead.patch, restrained ? .57f : .83f, -.08f);
    line(cue, answer[bar], bar, g, lead.patch == Patch::Bell ? Patch::Keys : Patch::Bell, .49f, .34f, -12);
  }
  return cue;
}
}  // namespace sol
