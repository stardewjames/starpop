// Opus — Stage 3, Crystal Palace: glass and pageantry at 148 BPM in E minor, B minor and G.
// Queen Mirra's waves share one E minor grid (sync group 31) with the warning. Her music
// plays with reflections: a motif answered by its mirror image, a lead shadowed by its clone
// an octave down, echoes ringing in a hall of glass, and a final race that lifts the tempo.
#pragma once
#include "opus_grooves.hpp"

namespace opus::crystal {
using namespace groove;

inline const Palette glass = [] {
  Palette p;
  p.lead = Patch::Pulse; p.counter = Patch::Chime; p.twin = Patch::Chime;
  p.comp = Patch::Organ; p.pad = Patch::Strings; p.arp = Patch::Bell; p.bass = Patch::SubBass;
  p.leadGain = .56f; p.counterGain = .48f; p.twinGain = .27f; p.compGain = .12f;
  p.padGain = .15f; p.arpGain = .20f; p.bassGain = .64f; p.drumGain = .74f;
  return p;
}();

inline const Palette regal = [] {
  Palette p = glass;
  p.lead = Patch::Brass; p.counter = Patch::Strings; p.leadGain = .64f; p.counterGain = .35f;
  p.compGain = .13f;
  return p;
}();

inline const Palette throneRoom = [] {
  Palette p = glass;
  p.lead = Patch::Lead; p.counter = Patch::Brass; p.comp = Patch::Piano;
  p.leadGain = .61f; p.counterGain = .40f; p.compGain = .17f;
  return p;
}();

inline const Palette court = [] {
  Palette p = glass;
  p.counter = Patch::Brass; p.counterGain = .37f; p.compGain = .13f; p.arpGain = .27f; p.arpShift = 12;
  return p;
}();

// Mirror Ward: the lead calls from the left, the chime answers inverted from the right.
inline const Palette looking = [] {
  Palette p = glass;
  p.leadPan = -.30f; p.counterPan = .34f; p.counterGain = .59f;
  return p;
}();

// Doppelganger: the clone doubles every note an octave down in brass.
inline const Palette shadow = [] {
  Palette p = glass;
  p.lead = Patch::Lead; p.twin = Patch::Brass; p.twinShift = -12; p.twinGain = .35f; p.leadGain = .59f;
  p.bass = Patch::SlapBass; p.bassGain = .60f;
  return p;
}();

// Hall of Mirrors: every phrase rings back a dotted eighth later, an octave up.
inline const Palette hallway = [] {
  Palette p = glass;
  p.lead = Patch::Flute; p.leadGain = .67f; p.twinGain = .29f; p.echoSteps = 3; p.echoShift = 12;
  p.arpGain = .19f;
  return p;
}();

inline const Palette spectrum = [] {
  Palette p = glass;
  p.lead = Patch::Lead; p.arp = Patch::Pluck; p.leadGain = .61f; p.arpGain = .19f; p.drumGain = .81f;
  return p;
}();

// ---- Flight -------------------------------------------------------------------------------

inline Song prismApproach() {
  constexpr std::string_view verse = "Em | Cmaj7 | G | D | Em | Cmaj7 | G | D",
                             climb = "Am7 | Em/G | Cmaj7 | D | Am7 | Em/G | C D | Bsus4 B7",
                             facets = "E5 - G5 - B5 - - - | C6 - - - B5 - G5 - | D6 - - - B5 - G5 - | A5 - - - F#5 - - - |"
                                      "E5 - G5 - B5 - E6 - | E6 - - - C6 - G5 - | B5 - - - D6 - G5 - | F#5 - - - A5 - - -",
                             refract = "C6 - - - A5 - E5 - | G5 - - - B5 - - - | E6 - - - B5 - G5 - | F#5 - - - A5 - D6 - |"
                                       "E6 - - - C6 - A5 - | B5 - - - G5 - E5 - | G5 - E5 - F#5 - A5 - | B5 - - - A5 - D#5 -";
  return {"Prism Approach", 148, "E minor", 0, &glass, {
      {4, "Em | Cmaj7 | G | D", &prism, KICK | BASS | ARP | PAD | HATS | CRASH | FILL},
      {8, verse, &prism, BAND | ARP | LEAD, facets},
      {8, climb, &prism, FULL, refract},
      {8, verse, &prism, FULL | HARMONY | DOUBLE, facets},
      {4, "Cmaj7 | D | Bsus4 | B7", &prism, ARP | PAD | BASS | RISE},
  }};
}

inline Song mirrorGateMarch() {
  constexpr std::string_view verse = "Bm | F#/A# | D/A | G | Em | Bm/F# | G A | F#7",
                             trio = "G | D/F# | Em7 | Bm | G | D/F# | Em7 | F#7sus4 F#7",
                             parade = "B4 - - B4 D5 - F#5 - | C#5 - - C#5 F#5 - A#5 - | D5 - - D5 F#5 - A5 - | B5 - - - G5 - - - |"
                                      "G5 - - G5 E5 - B4 - | D5 - - D5 F#5 - B5 - | B5 - G5 - C#6 - A5 - | A#5 - - - F#5 - C#5 -",
                             trioLine = "D6 - - - B5 - G5 - | F#5 - - - A5 - D6 - | E5 - G5 - B5 - D6 - | F#5 - - - B5 - - - |"
                                        "B5 - - - D6 - G5 - | A5 - - - F#5 - D5 - | G5 - - - E5 - B4 - | B4 - - - A#4 - - -",
                             inner = "F#4 - - - | F#4 - - - | F#4 - - - | G4 - - - | G4 - - - | F#4 - - - | G4 - A4 - | A#4 - - -";
  return {"Mirror Gate March", 148, "B minor", 0, &regal, {
      {4, "Bm | F#/A# | D/A | G", &march, SNARE | KICK | PERC | BASS | COMP | FILL | CRASH},
      {8, verse, &march, BAND | LEAD, parade},
      {8, trio, &march, BAND | PAD | LEAD | DOUBLE, trioLine},
      {8, verse, &march, BAND | PAD | LEAD | COUNTER | HARMONY, parade, inner},
      {4, "Em7 | Bm/F# | G A | F#7", &march, BAND | PAD | RISE},
  }};
}

inline Song throneOfRefraction() {
  constexpr std::string_view verse = "G | D/F# | Em | C | G/B | C | Am7 | D",
                             turn = "Em | Bm | C | G | Am7 | Em | Cmaj7 | Dsus4 D",
                             crown = "D5 - G5 - B5 - - A5 | A5 - - - F#5 - D5 - | E5 - G5 - B5 - - A5 | G5 - - - E5 - C5 - |"
                                     "D5 - G5 - B5 - D6 - | E6 - - - C6 - G5 - | A5 - C6 - E6 - D6 - | D6 - - - F#5 - A5 -",
                             vow = "B5 - - - G5 - E5 - | F#5 - - - D5 - B4 - | C5 - E5 - G5 - C6 - | B5 - - - D6 - - - |"
                                   "C6 - - - A5 - E5 - | G5 - - - B5 - E6 - | E6 - - - B5 - G5 - | G5 - - - F#5 - - -",
                             horns = "B4 - - - | A4 - - - | B4 - - - | G4 - - - | B4 - - - | G4 - - - | C5 - - - | A4 - - -";
  return {"Throne of Refraction", 148, "G major", 0, &throneRoom, {
      {8, verse, &throne, FULL, crown, horns},
      {8, turn, &throne, FULL | DOUBLE, vow},
      {4, "Cmaj7 | D | Em | Dsus4 D", &hall, PAD | ARP | BASS | HATS | RISE},
      {8, verse, &throne, FULL | HARMONY | DOUBLE, crown, horns},
      {4, "Am7 | Em | Cmaj7 | Dsus4 D", &throne, FULL | HARMONY,
       "C6 - - - A5 - E5 - | G5 - - - B5 - E6 - | E6 - - - B5 - G5 - | G5 - - - F#5 - - -"},
  }};
}

// ---- Queen Mirra --------------------------------------------------------------------------

inline constexpr int bossSync = 31;
inline constexpr std::string_view
    gridA = "Em | Cmaj7 | Am7 | B7 | Em | Cmaj7 | Am7 | Bsus4 B7",
    gridB = "Cmaj7 | D | Bm7 | Em | Am7 | D7 | Gmaj7 Cmaj7 | F#m7b5 B7",
    regalTheme = "G5 - - - E5 - - - | F#5 - - - A5 - - - | D6 - - - B5 - - - | E5 - - - G5 - B5 - |"
                 "C6 - - - A5 - - - | F#5 - - - C6 - - - | B5 - D6 - E6 - - - | C6 - A5 - B5 - D#6 -";

inline Song herMajestyApproaches() {
  return {"Her Majesty Approaches", 148, "E minor", bossSync, &court, {
      {8, gridA, &majesty, KICK | PERC | BASS | COMP | PAD | ARP | FILL | CRASH, {},
       "B4 - - - - - - - | B4 - - - - - - - | C5 - - - - - - - | B4 - - - A4 - - - |"
       "B4 - - - - - - - | B4 - - - - - - - | C5 - - - - - - - | B4 - - - - - - -"},
      {8, gridB, &majesty, KICK | PERC | BASS | COMP | PAD | ARP | COUNTER | FILL, {},
       "G4 - - - - - - - | F#4 - - - - - - - | F#4 - - - - - - - | G4 - - - - - - - |"
       "A4 - - - - - - - | A4 - - - - - - - | B4 - - - G4 - - - | A4 - - - D#4 - - -"},
  }};
}

inline Song mirrorWard() {
  constexpr std::string_view call = "E5 G5 B5 A5 G5 - - - | . | A5 C6 E6 D6 C6 - - - | . |"
                                    "B5 G5 E5 F#5 G5 - - - | . | C6 B5 A5 G5 E5 - - - | .",
                             reflection = ". | E5 C5 A4 B4 C5 - - - | . | A5 F#5 D#5 E5 F#5 - - - |"
                                          ". | A4 C5 E5 D5 C5 - - - | . | F#5 - E5 - D#5 - - -";
  return {"Mirror Ward", 148, "E minor", bossSync, &looking, {
      {8, gridA, &mirror, BAND | LEAD | COUNTER, call, reflection},
      {8, gridB, &mirror, BAND | PAD | LEAD, regalTheme},
      {8, gridA, &mirror, BAND | PAD | LEAD | COUNTER | HARMONY, call, reflection},
      {8, gridB, &mirror, FULL | DOUBLE, regalTheme},
  }};
}

inline Song doppelganger() {
  constexpr std::string_view stalk = "B5 - G5 - E5 - B4 - | C5 - E5 - G5 - B5 - | A5 - - - G5 - E5 - | D#5 - F#5 - A5 - - - |"
                                     "B5 - A5 - G5 - E5 - | G5 - - - E5 - C5 - | E5 - A5 - C6 - E6 - | E6 - - - D#6 - - -",
                             lunge = "E5 - - G5 - - B5 - | F#5 - - A5 - - D6 - | F#5 - - B5 - - D6 - | E6 - - B5 - - G5 - |"
                                     "A5 - - C6 - - E6 - | D6 - - C6 - - A5 - | B5 - - - E6 - - - | A5 - - - D#6 - - -";
  return {"Doppelganger", 148, "E minor", bossSync, &shadow, {
      {8, gridA, &clone, BAND | LEAD, stalk},
      {8, gridB, &clone, BAND | PAD | LEAD | DOUBLE, lunge},
      {8, gridA, &clone, BAND | LEAD | DOUBLE, stalk},
      {8, gridB, &clone, BAND | PAD | LEAD | DOUBLE | HARMONY, lunge},
  }};
}

inline Song hallOfMirrors() {
  constexpr std::string_view glint = "B5 - - G5 | G5 - E5 - | C6 - - A5 | F#5 - D#5 - | E6 - - B5 | C6 - B5 G5 | A5 - C6 E6 | E6 - D#6 -",
                             corridor = "G5 - - - | A5 - - - | B5 - D6 - | E6 - - - | E6 - C6 - | A5 - F#5 - | G5 - E5 - | A5 - B5 -";
  return {"Hall of Mirrors", 148, "E minor", bossSync, &hallway, {
      {8, gridA, &hall, BAND | ARP | PAD | LEAD | ECHO, glint},
      {8, gridB, &hall, BAND | ARP | PAD | LEAD | ECHO, corridor},
      {8, gridA, &hall, BAND | ARP | PAD | LEAD | ECHO | HARMONY, glint},
      {8, gridB, &hall, BAND | ARP | PAD | LEAD | ECHO | RISE, corridor},
  }};
}

inline Song prismCrossing() {
  constexpr std::string_view charge = "B4 - - E5 - - G5 - | B5 - - - G5 - E5 - | C6 - - E6 - - A5 - | B5 - - - A5 - F#5 - |"
                                      "G5 - - B5 - - E6 - | E6 - - - D6 - B5 - | C6 - - - E6 - A5 - | B5 - - - D#6 - - -";
  return {"Prism Cross", 158, "E minor", bossSync, &spectrum, {
      {8, gridA, &prismCross, BAND | ARP | LEAD, charge},
      {8, gridB, &prismCross, FULL | DOUBLE, regalTheme},
      {8, gridA, &prismCross, BAND | ARP | PAD | LEAD | HARMONY, charge},
      {8, gridB, &prismCross, FULL | HARMONY | DOUBLE | RISE, regalTheme},
  }, 4, true};
}

inline Song shardsOfDaylight() {
  return {"Shards of Daylight", 148, "G major", 0, &throneRoom, {
      {8, "G | A/G | Em7 | Cmaj7 | G | A/G | Cmaj7 | D7sus4 D7", &throne, FULL | DOUBLE,
       "D5 G5 A5 B5 - - - - | C#6 - B5 - A5 - E5 - | G5 - E5 - G5 B5 - - | B5 - A5 - G5 - - - |"
       "D5 G5 A5 B5 - - D6 - | E6 - C#6 - A5 - - - | G5 - A5 - B5 - C6 - | D6 - - - - - . .",
       "B4 - - - | C#5 - - - | B4 - - - | B4 - - - | B4 - - - | C#5 - - - | E5 - - - | C5 - - -"},
  }};
}

}  // namespace opus::crystal
