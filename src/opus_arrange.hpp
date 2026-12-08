// Opus's arranger. A song is a list of sections; each names its chords, a groove of drum, bass,
// comp and arpeggio patterns, the layers that play, and tracker melodies. compose() renders the
// song into the shared score.hpp Cue. Only Opus uses this file; other packs may author any way.
//
// Chords:   "Dmaj7 | E/D | Bm7 | G A"  one, two or four chords per bar; "%" repeats the last.
// Melodies: "A4 D5 E5 F#5 - - . . | ..." 1/2/4/8/16 tokens per bar; '-' ties, '.' rests;
//           suffix '!' accent, '?' soft, '^' staccato. Ties carry across bar lines.
// Patterns: 16 cells per bar (spaces ignored), up to four bars that cycle.
//   kick/snare  X loud  x normal  o ghost  f flam (snare)
//   hat         x closed  X accent  o open  r ride  R ride bell  s shaker
//   perc        c clap  C loud clap  k rim  t/T high/low tom  b block
//   bass        R/r root  O/o octave  5 fifth  F fifth below  3 third  7 seventh
//               a chromatic approach to the next chord  w scale step toward it   (- ties . rests)
//   comp        X x o chord hits (- ties)        arp  0-7 voicing index upward (- ties)
#pragma once
#include "score.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <vector>

namespace opus {

enum Layer : unsigned {
  KICK = 1u << 0, SNARE = 1u << 1, HATS = 1u << 2, PERC = 1u << 3,
  BASS = 1u << 4, COMP = 1u << 5, PAD = 1u << 6, ARP = 1u << 7,
  LEAD = 1u << 8, COUNTER = 1u << 9,
  HARMONY = 1u << 10,  // a chord-aware third under the lead
  DOUBLE = 1u << 11,   // the twin patch doubles the lead (usually an octave up)
  ECHO = 1u << 12,     // the twin patch answers the lead a few steps later
  CRASH = 1u << 13,    // cymbal on the section's downbeat
  FILL = 1u << 14,     // turnaround fills at phrase and section ends
  RISE = 1u << 15,     // noise riser through the section's last bar
  DRUMS = KICK | SNARE | HATS | PERC | CRASH | FILL,
  BAND = DRUMS | BASS | COMP,
  FULL = BAND | PAD | ARP | LEAD | COUNTER,
};

enum class Fill { None, Toms, Roll, Break, Lift };

struct Groove {
  std::string_view kick, snare, hat, perc, bass, comp, arp;
  float swing;  // delay of the off-eighth sixteenths, in sixteenths
  Fill fill;
};

struct Section {
  int bars;
  std::string_view chords;
  const Groove *groove;
  unsigned layers;
  std::string_view lead = {}, counter = {}, bassLine = {};  // bassLine replaces the groove's bass
  float energy = 1.0f;                                      // drum level
};

struct Palette {
  Patch lead = Patch::Lead, counter = Patch::Bell, twin = Patch::Chime;
  Patch comp = Patch::Piano, pad = Patch::Strings, arp = Patch::Pluck, bass = Patch::SubBass;
  float leadGain = .77f, counterGain = .53f, twinGain = .32f, compGain = .20f;
  float padGain = .13f, arpGain = .27f, bassGain = .67f, drumGain = .78f;
  int keysLow = 55, bassLow = 36;               // voicing floors (MIDI)
  int arpShift = 12, padShift = 0, compShift = 0, twinShift = 12;
  int echoSteps = 3, echoShift = 0;
  float strum = .04f, leadPan = -.06f, counterPan = .30f;
};

struct Song {
  const char *title;
  double bpm;
  std::string_view key;  // "D major", "E minor"
  int sync;              // nonzero: cues sharing it share the bar-by-bar chord grid
  const Palette *palette;
  std::vector<Section> sections;
  int phraseBars = 4;
  bool glide = false;
  float crossfade = 0.0f;
};

namespace arrange {

using Bar = std::vector<std::string_view>;
inline constexpr int letterPc[7] = {9, 11, 0, 2, 4, 5, 7};  // A..G

inline bool space(char c) { return c == ' ' || c == '\n' || c == '\t'; }

inline std::vector<Bar> splitBars(std::string_view text) {
  std::vector<Bar> out;
  if (text.empty()) return out;
  out.emplace_back();
  for (std::size_t i = 0; i < text.size();) {
    if (text[i] == '|') { out.emplace_back(); ++i; continue; }
    if (space(text[i])) { ++i; continue; }
    std::size_t j = i;
    while (j < text.size() && text[j] != '|' && !space(text[j])) ++j;
    out.back().push_back(text.substr(i, j - i));
    i = j;
  }
  if (out.back().empty()) out.pop_back();
  return out;
}

// A letter and its accidentals, as semitones above C (may fall outside 0..11).
inline bool readPitch(std::string_view &t, int &semis) {
  if (t.empty() || t[0] < 'A' || t[0] > 'G') return false;
  semis = letterPc[t[0] - 'A'];
  t.remove_prefix(1);
  while (!t.empty() && (t[0] == '#' || t[0] == 'b')) {
    semis += t[0] == '#' ? 1 : -1;
    t.remove_prefix(1);
  }
  return true;
}
inline int wrap12(int n) { return (n % 12 + 12) % 12; }

struct Chord {
  int root = 0, bass = 0;
  std::array<int, 4> tones{};  // four voices as intervals above the root
  std::array<int, 6> pcs{};    // distinct pitch classes the chord implies
  int pcCount = 0;
  bool has(int pc) const { return std::find(pcs.begin(), pcs.begin() + pcCount, wrap12(pc)) != pcs.begin() + pcCount; }
  void add(int pc) { if (!has(pc) && pcCount < 6) pcs[std::size_t(pcCount++)] = wrap12(pc); }
};

inline bool parseChord(std::string_view t, Chord &c) {
  int r;
  if (!readPitch(t, r)) return false;
  c = {};
  c.root = wrap12(r);
  std::string_view quality = t, slash;
  if (const auto s = t.find('/'); s != t.npos) { quality = t.substr(0, s); slash = t.substr(s + 1); }
  struct Quality { std::string_view name; std::array<int, 4> voices; };
  static constexpr Quality table[] = {
      {"", {0, 4, 7, 12}},      {"m", {0, 3, 7, 12}},       {"5", {0, 7, 12, 19}},
      {"7", {0, 4, 7, 10}},     {"maj7", {0, 4, 7, 11}},    {"m7", {0, 3, 7, 10}},
      {"mmaj7", {0, 3, 7, 11}}, {"m7b5", {0, 3, 6, 10}},    {"dim", {0, 3, 6, 12}},
      {"dim7", {0, 3, 6, 9}},   {"aug", {0, 4, 8, 12}},     {"sus2", {0, 2, 7, 12}},
      {"sus4", {0, 5, 7, 12}},  {"7sus4", {0, 5, 7, 10}},   {"6", {0, 4, 7, 9}},
      {"m6", {0, 3, 7, 9}},     {"add9", {0, 4, 7, 14}},    {"madd9", {0, 3, 7, 14}},
      {"9", {0, 4, 10, 14}},    {"maj9", {0, 4, 11, 14}},   {"m9", {0, 3, 10, 14}},
      {"7b9", {0, 4, 10, 13}},  {"maj7#11", {0, 4, 11, 18}}, {"m11", {0, 3, 10, 17}},
      {"9sus4", {0, 5, 10, 14}},
  };
  const Quality *q = nullptr;
  for (const auto &e : table) if (e.name == quality) q = &e;
  if (!q) return false;
  c.tones = q->voices;
  for (int iv : c.tones) c.add(c.root + iv);
  if (!c.has(c.root + 6) && !c.has(c.root + 8)) c.add(c.root + 7);  // ninths imply their fifth
  c.bass = c.root;
  if (!slash.empty()) {
    int b;
    if (!readPitch(slash, b) || !slash.empty()) return false;
    c.bass = wrap12(b);
    c.add(c.bass);
  }
  return true;
}

// A close four-voice voicing, floored at `low`, that moves least from `prev`. Voices cycle
// through the chord's distinct tones, so a triad doubles whichever tone tops the stack.
inline std::array<int, 4> voiceLead(const Chord &c, const std::array<int, 4> *prev, int low) {
  std::array<int, 4> pcs{}, best{};
  std::size_t n = 0;
  for (int iv : c.tones) {
    const int p = wrap12(c.root + iv);
    if (std::find(pcs.begin(), pcs.begin() + n, p) == pcs.begin() + n) pcs[n++] = p;
  }
  int bestCost = 1 << 30;
  for (std::size_t r = 0; r < n; ++r) {
    std::array<int, 4> v{};
    v[0] = low + wrap12(pcs[r] - low);
    for (std::size_t i = 1; i < 4; ++i) {
      int m = v[i - 1] + 1;
      while (wrap12(m) != pcs[(r + i) % n]) ++m;
      v[i] = m;
    }
    int cost = 0;
    if (prev) for (std::size_t i = 0; i < 4; ++i) cost += std::abs(v[i] - (*prev)[i]);
    else cost = std::abs(v[0] + v[3] - 2 * (low + 9));
    cost += std::max(0, v[3] - (low + 19)) * 3;  // keep the top voice from climbing
    if (cost < bestCost) { bestCost = cost; best = v; }
  }
  return best;
}

struct Voiced {
  Chord chord;
  std::array<int, 4> keys{};
  int bass = 0, start = 0, length = 0;
};

struct Pattern {
  std::array<char, 64> cell{};
  int bars = 0;
  char at(int bar, int step) const { return bars ? cell[std::size_t((bar % bars) * 16 + step)] : '.'; }
  // Steps a hit at `step` lasts: itself plus the ties after it in the bar.
  int span(int bar, int step) const {
    int n = 1;
    while (step + n < 16 && at(bar, step + n) == '-') ++n;
    return n;
  }
};

struct MelodyNote { int step, midi; float length, velocity, gate; };

class Composer {
public:
  explicit Composer(const Song &song) : song_(song), pal_(*song.palette) {}

  Cue run() {
    parseKey();
    for (const auto &s : song_.sections) totalBars_ += s.bars;
    if (totalBars_ <= 0) fail("song has no bars", song_.title);
    if (song_.phraseBars > 1 && totalBars_ % song_.phraseBars) fail("bars do not fill whole phrases", song_.title);
    cue_ = Cue{song_.title, song_.bpm, song_.sync, std::vector<ScoreStep>(std::size_t(totalBars_) * 16),
               key_, minor_, song_.glide, song_.crossfade, song_.phraseBars};
    chordAt_.assign(std::size_t(totalBars_) * 16, 0);
    buildHarmony();
    int firstBar = 0;
    for (const Section &s : song_.sections) {
      renderSection(s, firstBar);
      firstBar += s.bars;
    }
    return std::move(cue_);
  }

private:
  const Song &song_;
  const Palette &pal_;
  Cue cue_{nullptr, 120, 0, {}};
  int key_ = 0, totalBars_ = 0;
  bool minor_ = false;
  std::vector<Voiced> chords_;
  std::vector<int> chordAt_;

  [[noreturn]] void fail(const char *what, std::string_view near) const {
    std::fprintf(stderr, "Opus score error in \"%s\": %s near \"%.*s\"\n", song_.title, what,
                 int(near.size()), near.data());
    std::abort();
  }

  void parseKey() {
    std::string_view k = song_.key;
    int semis;
    if (!readPitch(k, semis)) fail("bad key", song_.key);
    key_ = wrap12(semis);
    minor_ = k.find("minor") != k.npos;
  }

  bool inScale(int pc) const {
    static constexpr int major[] = {0, 2, 4, 5, 7, 9, 11}, minor[] = {0, 2, 3, 5, 7, 8, 10};
    const int d = wrap12(pc - key_);
    for (int s : minor_ ? minor : major) if (s == d) return true;
    return false;
  }

  static float wobble(int step, int lane) {
    std::uint32_t h = std::uint32_t(step) * 2654435761u ^ std::uint32_t(lane) * 2246822519u;
    h ^= h >> 15; h *= 2246822519u; h ^= h >> 13;
    return float(h & 0xffff) / 32767.5f - 1.0f;
  }

  const Voiced &chordAt(int step) const {
    return chords_[std::size_t(chordAt_[std::size_t(wrap(step))])];
  }
  int wrap(int step) const { const int n = totalBars_ * 16; return (step % n + n) % n; }

  void buildHarmony() {
    int bar0 = 0;
    for (const Section &s : song_.sections) {
      const auto bars = splitBars(s.chords);
      if (bars.empty()) fail("section has no chords", s.chords);
      std::string_view held;
      for (int b = 0; b < s.bars; ++b) {
        const Bar &tokens = bars[std::size_t(b) % bars.size()];
        const int count = int(tokens.size());
        if (count != 1 && count != 2 && count != 4) fail("use 1, 2 or 4 chords per bar", s.chords);
        for (int i = 0; i < count; ++i) {
          const int step = (bar0 + b) * 16 + i * 16 / count;
          std::string_view tok = tokens[std::size_t(i)];
          if (tok == "%") {
            if (held.empty()) fail("'%' needs a chord before it", s.chords);
            tok = held;
          }
          // Restate a held chord at each section start and every two bars so pads breathe.
          const bool same = tok == held && !chords_.empty() && step - chords_.back().start < 32 && b != 0;
          if (!same) {
            Voiced v;
            if (!parseChord(tok, v.chord)) fail("unknown chord", tok);
            v.keys = voiceLead(v.chord, chords_.empty() ? nullptr : &chords_.back().keys, pal_.keysLow);
            v.bass = pal_.bassLow + wrap12(v.chord.bass - pal_.bassLow);
            v.start = step;
            chords_.push_back(v);
          }
          held = tok;
          const int span = 16 / count;
          chords_.back().length = step + span - chords_.back().start;
          for (int k = 0; k < span; ++k) chordAt_[std::size_t(step + k)] = int(chords_.size()) - 1;
        }
      }
      bar0 += s.bars;
    }
  }

  Pattern pattern(std::string_view text) const {
    Pattern p;
    int n = 0;
    for (char c : text) {
      if (space(c) || c == '|') continue;
      if (n == 64) fail("pattern longer than four bars", text);
      p.cell[std::size_t(n++)] = c;
    }
    if (n % 16) fail("pattern is not whole bars", text);
    p.bars = n / 16;
    return p;
  }

  void add(int step, Patch patch, int midi, float length, float gain, float pan, float offset = 0) {
    if (gain <= 0.001f) return;
    cue_.steps[std::size_t(wrap(step))].push_back({patch, midi, std::max(0.35f, length), gain, pan, std::max(0.0f, offset)});
  }

  static bool plucky(Patch p) {
    return p == Patch::Pluck || p == Patch::Bell || p == Patch::Chime || p == Patch::Marimba || p == Patch::Piano;
  }

  // ---- Drums --------------------------------------------------------------
  void drums(const Section &s, const Groove &g, int bar, int abs0, int fillFrom, Fill fill, bool firstBar) {
    const unsigned L = s.layers;
    const float dg = pal_.drumGain * s.energy;
    const Pattern kick = pattern(g.kick), snare = pattern(g.snare), hat = pattern(g.hat), perc = pattern(g.perc);
    if ((L & CRASH) && firstBar) add(abs0, Patch::Crash, 79, 10, dg * .42f, .18f);
    for (int st = 0; st < 16; ++st) {
      const int at = abs0 + st;
      const float sw = st % 4 == 2 ? g.swing : 0;
      const float hum = 1 + .05f * wobble(at, 1);
      if (st >= fillFrom) continue;
      if (L & KICK) {
        const char c = kick.at(bar, st);
        if (c != '.') add(at, Patch::Kick, 0, 2.2f, dg * hum * (c == 'X' ? 1.0f : c == 'x' ? .82f : .5f), 0, sw);
      }
      if (L & SNARE) {
        const char c = snare.at(bar, st);
        if (c == 'f') {
          add(at, Patch::Snare, 0, 1.2f, dg * .30f, -.12f, sw);
          add(at, Patch::Snare, 0, 1.8f, dg * .72f * hum, -.06f, sw + .22f);
        } else if (c != '.') {
          add(at, Patch::Snare, 0, 1.8f, dg * hum * (c == 'X' ? .86f : c == 'x' ? .70f : .27f), -.06f, sw);
        }
      }
      if (L & HATS) {
        const char c = hat.at(bar, st);
        const float h = dg * (1 + .08f * wobble(at, 2));
        switch (c) {
          case 'x': add(at, Patch::Hat, 42, .5f, h * (st % 4 == 2 ? .40f : .31f), .30f, sw); break;
          case 'X': add(at, Patch::Hat, 42, .7f, h * .50f, .30f, sw); break;
          case 'o': add(at, Patch::Hat, 46, 2.6f, h * .40f, .34f, sw); break;
          case 'r': add(at, Patch::Ride, 0, 2.2f, h * .34f, .38f, sw); break;
          case 'R': add(at, Patch::Ride, 0, 3.4f, h * .50f, .38f, sw); break;
          case 's': add(at, Patch::Hat, 42, .3f, h * .17f, -.30f, sw); break;
          default: break;
        }
      }
      if (L & PERC) {
        const char c = perc.at(bar, st);
        switch (c) {
          case 'c': add(at, Patch::Clap, 0, 1.6f, dg * .50f * hum, .12f, sw); break;
          case 'C': add(at, Patch::Clap, 0, 1.8f, dg * .68f * hum, .12f, sw); break;
          case 'k': add(at, Patch::Rim, 0, .7f, dg * .42f * hum, -.24f, sw); break;
          case 't': add(at, Patch::Tom, 50, 1.5f, dg * .50f, -.30f, sw); break;
          case 'T': add(at, Patch::Tom, 43, 1.6f, dg * .55f, .26f, sw); break;
          case 'b': add(at, Patch::Rim, 84, .6f, dg * .36f * hum, .40f, sw); break;
          default: break;
        }
      }
    }
    if (fill == Fill::None) return;
    const float f = dg;
    switch (fill) {
      case Fill::Toms:
        if (fillFrom <= 12) {
          constexpr int toms[4] = {52, 49, 46, 42};
          for (int i = 0; i < 4; ++i) add(abs0 + 12 + i, Patch::Tom, toms[i], 1.5f, f * (.52f + .05f * i), -.36f + .24f * i);
          if (fillFrom <= 8) { add(abs0 + 8, Patch::Snare, 0, 1.6f, f * .55f, -.06f); add(abs0 + 10, Patch::Snare, 0, 1.6f, f * .62f, -.06f); }
        } else {
          add(abs0 + 14, Patch::Tom, 49, 1.4f, f * .50f, -.28f);
          add(abs0 + 15, Patch::Tom, 44, 1.5f, f * .54f, .26f);
        }
        break;
      case Fill::Roll:
        for (int st = fillFrom; st < 16; ++st)
          add(abs0 + st, Patch::Snare, 0, 1.2f, f * (.26f + .5f * float(st - fillFrom) / float(16 - fillFrom)), -.06f);
        break;
      case Fill::Break:
        add(abs0 + fillFrom, Patch::Snare, 0, 2.4f, f * .80f, -.06f);
        add(abs0 + fillFrom, Patch::Kick, 0, 2.2f, f * .90f, 0);
        break;
      case Fill::Lift:
        for (int st = fillFrom; st < 16; st += 2) add(abs0 + st, Patch::Snare, 0, 1.4f, f * (.32f + .05f * float(st - fillFrom)), -.06f);
        add(abs0 + 15, Patch::Snare, 0, 1.2f, f * .60f, -.06f);
        break;
      case Fill::None: break;
    }
  }

  // ---- Bass, comp, arpeggio, pad -----------------------------------------
  int nextBassFrom(int step) const {
    const Voiced &cur = chordAt(step);
    for (int s = step + 1; s < step + 32; ++s) {
      const Voiced &v = chordAt(s);
      if (&v != &cur) return v.bass;
    }
    return cur.bass;
  }

  int bassNote(char c, int step, const Voiced &v) const {
    const Chord &ch = v.chord;
    auto up = [&](int pc) { return v.bass + wrap12(pc - v.bass); };
    switch (c) {
      case 'R': case 'r': return v.bass;
      case 'O': case 'o': return v.bass + 12;
      case '5': return up(ch.root + 7);
      case 'F': return up(ch.root + 7) - 12;
      case '3': return up(ch.root + ch.tones[1]);
      case '7': {
        for (int iv : ch.tones) if (wrap12(iv) == 10 || wrap12(iv) == 11) return up(ch.root + iv);
        return v.bass + 12;
      }
      case 'a': case 'w': {
        int next = nextBassFrom(step);
        if (std::abs(next - v.bass) > 6) next += next > v.bass ? -12 : 12;
        const bool rising = next >= v.bass;
        if (c == 'a') return next == v.bass ? v.bass + 7 : rising ? next - 1 : next + 1;
        int n = rising ? next - 1 : next + 1;
        while (!inScale(n) || n == next) n += rising ? -1 : 1;
        return n;
      }
      default: return -1;
    }
  }

  void bass(const Groove &g, int bar, int abs0, int fillFrom) {
    const Pattern p = pattern(g.bass);
    for (int st = 0; st < 16; ++st) {
      const char c = p.at(bar, st);
      if (c == '.' || c == '-' || (st >= fillFrom && st != fillFrom)) continue;
      const Voiced &v = chordAt(abs0 + st);
      const int midi = bassNote(c, abs0 + st, v);
      if (midi < 0) fail("unknown bass cell", std::string_view(&c, 1));
      const bool shortHit = c == 'r' || c == 'o';
      const float len = float(p.span(bar, st)) * (shortHit ? .5f : .9f);
      const float vel = (c == 'R' || c == 'O' ? 1.0f : .82f) * (st % 4 == 0 ? 1.0f : .86f) * (1 + .04f * wobble(abs0 + st, 3));
      add(abs0 + st, pal_.bass, midi, len, pal_.bassGain * vel, 0, st % 4 == 2 ? g.swing : 0);
    }
  }

  void comp(const Section &s, const Groove &g, int bar, int abs0, int fillFrom) {
    const Pattern p = pattern(g.comp);
    for (int st = 0; st < 16; ++st) {
      const char c = p.at(bar, st);
      if ((c != 'X' && c != 'x' && c != 'o') || st >= fillFrom) continue;
      const Voiced &v = chordAt(abs0 + st);
      const float vel = (c == 'X' ? 1.0f : c == 'x' ? .80f : .55f) * (1 + .05f * wobble(abs0 + st, 4)) * (.85f + .15f * s.energy);
      const float len = float(p.span(bar, st)) * .92f;
      for (std::size_t i = 0; i < 4; ++i)
        add(abs0 + st, pal_.comp, v.keys[i] + pal_.compShift, len, pal_.compGain * vel * (i == 3 ? 1.0f : .88f),
            (float(i) - 1.5f) * .26f, (st % 4 == 2 ? g.swing : 0) + float(i) * pal_.strum);
    }
  }

  void arp(const Groove &g, int bar, int abs0, int fillFrom) {
    const Pattern p = pattern(g.arp);
    for (int st = 0; st < 16; ++st) {
      const char c = p.at(bar, st);
      if (c < '0' || c > '7' || st >= fillFrom) continue;
      const int idx = c - '0';
      const Voiced &v = chordAt(abs0 + st);
      const int midi = v.keys[std::size_t(idx % 4)] + 12 * (idx / 4) + pal_.arpShift;
      const float vel = (st % 4 == 0 ? 1.0f : .80f) * (1 + .06f * wobble(abs0 + st, 5));
      add(abs0 + st, pal_.arp, midi, float(p.span(bar, st)) * .85f, pal_.arpGain * vel, idx % 2 ? .42f : -.40f,
          st % 4 == 2 ? g.swing : 0);
    }
  }

  void pads(const Section &s, int firstBar) {
    const int from = firstBar * 16, to = (firstBar + s.bars) * 16;
    for (const Voiced &v : chords_) {
      if (v.start < from || v.start >= to) continue;
      for (std::size_t i = 0; i < 4; ++i)
        add(v.start, pal_.pad, v.keys[i] + pal_.padShift, float(v.length) + .6f, pal_.padGain * (i == 3 ? 1.0f : .9f),
            (float(i) - 1.5f) * .36f);
    }
  }

  // ---- Melodies ------------------------------------------------------------
  std::vector<MelodyNote> melody(std::string_view text, int firstBar, int bars) const {
    std::vector<MelodyNote> out;
    const auto parsed = splitBars(text);
    if (parsed.empty()) return out;
    bool open = false;
    for (int b = 0; b < bars; ++b) {
      const Bar &tokens = parsed[std::size_t(b) % parsed.size()];
      const int count = int(tokens.size());
      if (count == 0 || 16 % count) fail("use 1, 2, 4, 8 or 16 notes per bar", text);
      const int width = 16 / count;
      for (int i = 0; i < count; ++i) {
        std::string_view t = tokens[std::size_t(i)];
        const int step = (firstBar + b) * 16 + i * width;
        if (t == "-") {
          if (open) out.back().length += float(width);
          continue;
        }
        if (t == ".") { open = false; continue; }
        float vel = 1, gate = 1;
        while (!t.empty() && (t.back() == '!' || t.back() == '?' || t.back() == '^')) {
          if (t.back() == '!') vel *= 1.18f;
          else if (t.back() == '?') vel *= .68f;
          else gate *= .5f;
          t.remove_suffix(1);
        }
        int semis;
        std::string_view rest = t;
        if (!readPitch(rest, semis) || rest.size() != 1 || rest[0] < '0' || rest[0] > '8') fail("bad note", tokens[std::size_t(i)]);
        const int midi = (rest[0] - '0' + 1) * 12 + semis;
        const int inBar = i * width;
        vel *= inBar % 8 == 0 ? 1.0f : inBar % 4 == 0 ? .93f : .86f;
        out.push_back({step, midi, float(width), vel, gate});
        open = true;
      }
    }
    return out;
  }

  void emit(const std::vector<MelodyNote> &notes, Patch patch, float gain, float pan, int shift, int delay, float swing) {
    const float gate = plucky(patch) ? .80f : .93f;
    for (const auto &n : notes) {
      const float len = std::max(.5f, n.length * gate * n.gate);
      const float hum = 1 + .04f * wobble(n.step, 6 + int(patch));
      add(n.step + delay, patch, n.midi + shift, len, gain * n.velocity * hum, pan, (n.step + delay) % 4 == 2 ? swing : 0);
    }
  }

  // Under each lead note: a chord tone a third, sixth or fourth/fifth below; else the diatonic
  // third below if it rubs no chord tone by a semitone; else the nearest chord tone below.
  std::vector<MelodyNote> harmony(const std::vector<MelodyNote> &lead) const {
    std::vector<MelodyNote> out;
    for (const auto &n : lead) {
      const Chord &c = chordAt(n.step).chord;
      int pick = -1;
      for (int d : {3, 4, 8, 9, 5, 7}) if (c.has(n.midi - d)) { pick = n.midi - d; break; }
      if (pick < 0) {
        int below = n.midi - 1, steps = 0;
        while (steps < 2) { if (inScale(below)) ++steps; if (steps < 2) --below; }
        bool rubs = false;
        for (int i = 0; i < c.pcCount; ++i) {
          const int d = wrap12(below - c.pcs[std::size_t(i)]);
          rubs = rubs || d == 1 || d == 11;
        }
        if (!rubs) pick = below;
      }
      for (int d = 2; pick < 0 && d < 12; ++d) if (c.has(n.midi - d)) pick = n.midi - d;
      out.push_back({n.step, pick, n.length, n.velocity, n.gate});
    }
    return out;
  }

  void renderSection(const Section &s, int firstBar) {
    const Groove &g = *s.groove;
    const unsigned L = s.layers;
    const bool drumsOn = (L & (KICK | SNARE | HATS | PERC)) != 0;
    for (int b = 0; b < s.bars; ++b) {
      const int abs0 = (firstBar + b) * 16;
      const bool last = b == s.bars - 1;
      const bool phraseEnd = !last && s.bars >= 8 && b % 4 == 3;
      Fill fill = Fill::None;
      int fillFrom = 16;
      if ((L & FILL) && drumsOn && (last || phraseEnd) && g.fill != Fill::None) {
        fill = g.fill;
        if (last) fillFrom = g.fill == Fill::Roll || g.fill == Fill::Lift ? 8 : 12;
        else fillFrom = g.fill == Fill::Break ? 16 : 14;
        if (phraseEnd && g.fill == Fill::Break) fill = Fill::None;
        if (phraseEnd && fill != Fill::None) fill = Fill::Toms;
      }
      if (drumsOn || (L & CRASH)) drums(s, g, b, abs0, fillFrom, fill, b == 0);
      const int stopFrom = fill == Fill::Break ? fillFrom : 16;
      if ((L & BASS) && s.bassLine.empty()) bass(g, b, abs0, stopFrom);
      if (L & COMP) comp(s, g, b, abs0, stopFrom);
      if (L & ARP) arp(g, b, abs0, stopFrom);
      if ((L & RISE) && last) add(abs0, Patch::Sweep, 55, 16, pal_.drumGain * .26f, .1f);
    }
    if (L & PAD) pads(s, firstBar);
    const float swing = g.swing;
    if ((L & BASS) && !s.bassLine.empty())
      emit(melody(s.bassLine, firstBar, s.bars), pal_.bass, pal_.bassGain, 0, 0, 0, swing);
    if ((L & COUNTER) && !s.counter.empty())
      emit(melody(s.counter, firstBar, s.bars), pal_.counter, pal_.counterGain, pal_.counterPan, 0, 0, swing);
    if (s.lead.empty()) return;
    const auto lead = melody(s.lead, firstBar, s.bars);
    if (L & LEAD) emit(lead, pal_.lead, pal_.leadGain, pal_.leadPan, 0, 0, swing);
    if (L & HARMONY) emit(harmony(lead), pal_.lead, pal_.leadGain * .52f, -pal_.leadPan + .22f, 0, 0, swing);
    if (L & DOUBLE) emit(lead, pal_.twin, pal_.twinGain, .24f, pal_.twinShift, 0, swing);
    if (L & ECHO) emit(lead, pal_.twin, pal_.twinGain * .85f, -.42f, pal_.echoShift, pal_.echoSteps, swing);
  }
};

}  // namespace arrange

inline Cue compose(const Song &song) { return arrange::Composer(song).run(); }

}  // namespace opus
