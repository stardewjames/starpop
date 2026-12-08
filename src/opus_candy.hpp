// Opus — Stage 1, Candy Nebula: bubblegum pop at 140 BPM in F major and its relative D minor.
// Gumball Grande's four waves share one 16-bar D minor grid (sync group 11) with the warning,
// so each phase change continues mid-phrase; the last wave also lifts the tempo.
#pragma once
#include "opus_grooves.hpp"

namespace opus::candy {
using namespace groove;

inline const Palette pop = [] {
  Palette p;
  p.lead = Patch::Pulse; p.counter = Patch::Marimba; p.twin = Patch::Chime;
  p.comp = Patch::Pluck; p.pad = Patch::Pad; p.arp = Patch::Marimba; p.bass = Patch::SlapBass;
  p.leadGain = .59f; p.counterGain = .56f; p.twinGain = .27f; p.compGain = .17f;
  p.padGain = .13f; p.arpGain = .27f; p.bassGain = .58f; p.drumGain = .76f;
  return p;
}();

inline const Palette arcade = [] {
  Palette p = pop;
  p.lead = Patch::Lead; p.counter = Patch::Pluck; p.comp = Patch::Keys;
  p.leadGain = .64f; p.compGain = .19f; p.strum = .03f;
  return p;
}();

// Volley: the lead serves from the left, the marimba returns from the right.
inline const Palette rally = [] {
  Palette p = pop;
  p.leadPan = -.32f; p.counterPan = .36f; p.counterGain = .64f;
  return p;
}();

inline const Palette jawbreaker = [] {
  Palette p = pop;
  p.lead = Patch::Brass; p.comp = Patch::Organ; p.pad = Patch::Strings;
  p.leadGain = .67f; p.compGain = .13f; p.bassGain = .71f; p.drumGain = .83f;
  return p;
}();

inline const Palette alarm = [] {
  Palette p = pop;
  p.pad = Patch::Strings; p.arp = Patch::Pulse; p.bass = Patch::SubBass;
  p.padGain = .16f; p.arpGain = .15f; p.bassGain = .63f; p.counter = Patch::Bell;
  return p;
}();

// ---- Flight -------------------------------------------------------------------------------

inline Song sugarCometExpress() {
  constexpr std::string_view verse = "F | Am7 | Bbmaj7 | C | F | Am7 | Gm7 | C7sus4 C7",
                             chorus = "Bbmaj7 | C/Bb | Am7 | Dm7 | Gm7 | C | F/A Bb | C7sus4 C7",
                             hook = "F5 . F5 G5 A5 . C6 . | A5 - - G5 - - E5 . | D5 . D5 F5 A5 . D6 . | C6 - - Bb5 - - G5 . |"
                                    "F5 . F5 G5 A5 . C6 . | E6 - - D6 C6 - A5 . | Bb5 - G5 - D5 - F5 - | G5 - - - E5 - - -",
                             lift = "D6 - - - C6 - A5 - | E6 - - - D6 - C6 - | C6 - A5 - E5 - G5 - | F5 - - - D5 - F5 A5 |"
                                    "Bb5 - - - D6 - G5 - | C6 - - - Bb5 - G5 - | A5 - C6 - D6 - - - | C6 - - - Bb5 - G5 -",
                             sprinkle = ". . A5 . . . C6 . | . . G5 . . . E5 . | . . F5 . . . A5 . | . . E5 . . . G5 . |"
                                        ". . A5 . . . C6 . | . . G5 . . . E5 . | . . D5 . . . F5 . | . . Bb4 . . . G4 .";
  return {"Sugar Comet Express", 140, "F major", 0, &pop, {
      {4, "F | Dm7 | Bbmaj7 | C7sus4 C7", &candyPop, KICK | HATS | BASS | ARP | PAD | CRASH | FILL},
      {8, verse, &candyPop, BAND | LEAD, hook},
      {8, chorus, &candyPop, FULL | DOUBLE, lift, sprinkle},
      {8, verse, &candyPop, BAND | LEAD | HARMONY | ARP, hook},
      {4, "Bbmaj7 | C | Am7 Dm7 | Gm7 C7", &candyPop, BASS | PAD | ARP | HATS | COUNTER | RISE, {}, sprinkle},
  }};
}

inline Song taffySwitchback() {
  constexpr std::string_view riffChords = "Dm7 | G7 | Dm7 | G7 | Dm7 | G7 | Bbmaj7 | A7",
                             bridge = "Gm7 | C7 | Fmaj7 | Bbmaj7 | Em7b5 | A7 | Dm7 | A7",
                             riff = "A5 . . F5 . G5 A5 . | B5 . . G5 . F5 D5 . | A5 . . F5 . G5 A5 C6 | D6 - B5 . G5 . . . |"
                                    "A5 . . F5 . G5 A5 . | B5 . . G5 . F5 D5 . | D6 - C6 - A5 - F5 - | E5 - - - C#5 - E5 G5",
                             stretch = "Bb5 - - A5 Bb5 - D6 - | E5 - G5 - Bb5 - C6 - | A5 - - - - - G5 F5 | D5 - - - F5 - A5 - |"
                                       "G5 - - - Bb5 - - - | C#6 - - - A5 - E5 - | F5 - D5 - A4 - C5 - | C#5 - E5 - A5 - G5 -",
                             answer = ". . D5 . . . . . | . . . . . . B4 . | . . D5 . . . . . | . . . . . . F5 . |"
                                      ". . D5 . . . . . | . . . . . . B4 . | . . F5 . . . . . | . . . . . . . .";
  return {"Taffy Switchback", 140, "D minor", 0, &arcade, {
      {4, "Dm7 | G7 | Dm7 | G7", &candyFunk, BAND},
      {8, riffChords, &candyFunk, BAND | LEAD, riff},
      {8, riffChords, &candyFunk, BAND | LEAD | COUNTER | DOUBLE, riff, answer},
      {8, bridge, &candyFunk, BAND | PAD | LEAD | HARMONY, stretch},
      {4, "Dm7 | G7 | Dm7 | A7", &candyFunk, BAND | LEAD | COUNTER,
       "A5 . . F5 . G5 A5 . | B5 . . G5 . F5 D5 . | A5 . . F5 . G5 A5 C6 | C#6 - - - A5 - E5 G5",
       ". . D5 . . . . . | . . . . . . B4 . | . . D5 . . . . . | ."},
  }};
}

inline Song gumdropGravity() {
  constexpr std::string_view verse = "Bb | F/A | Gm7 | Eb | Bb/D | Eb | Cm7 | F7sus4 F",
                             chorus = "Eb | F | Dm7 | Gm7 | Eb | F | Gm7 F/A | Bb",
                             tune = "F5 - Bb5 - D6 - C6 Bb5 | A5 - - - C6 - - - | G5 - Bb5 - D6 - - - | Eb6 - Bb5 - G5 - Bb5 - |"
                                    "D6 - - - Bb5 - F5 - | G5 - - - Bb5 - Eb6 - | Eb6 - C6 - Bb5 - G5 - | F5 - - - A5 - C6 -",
                             soar = "G5 - - - Bb5 - - G5 | A5 - - - C6 - - A5 | F5 - A5 - D6 - C6 - | Bb5 - - - - - . . |"
                                    "Eb6 - - - Bb5 - G5 - | C6 - - - A5 - F5 - | G5 - Bb5 - A5 - C6 - | D6 - - - - - . .",
                             floatLine = "Bb4 - - - | C5 - - - | D5 - - - | Bb4 - - - | Bb4 - - - | C5 - - - | D5 - C5 - | D5 - - -";
  return {"Gumdrop Gravity", 140, "Bb major", 0, &pop, {
      {8, verse, &candyFour, BAND | LEAD | ARP, tune},
      {8, chorus, &candyFour, FULL | DOUBLE, soar, floatLine},
      {4, "Eb | F | Gm7 | F7sus4 F", &candyFour, PAD | ARP | BASS | HATS | RISE},
      {8, verse, &candyFour, FULL | HARMONY, tune, "D5 - - - | C5 - - - | D5 - - - | Eb5 - - - | D5 - - - | Eb5 - - - | Eb5 - - - | C5 - - -"},
      {8, chorus, &candyFour, FULL | HARMONY | DOUBLE, soar, floatLine},
  }};
}

// ---- Gumball Grande -----------------------------------------------------------------------

inline constexpr int bossSync = 11;
inline constexpr std::string_view
    gridA = "Dm | Bb | C | A7 | Dm | Bb | Gm7 | A7",
    gridB = "Bbmaj7 | C | Am7 | Dm7 | Gm7 | C7 | Fmaj7 Em7b5 | A7",
    gumballTheme = "D6 - C6 - A5 - F5 - | E5 - G5 - C6 - - - | E6 - - - C6 - A5 - | F5 - - - A5 - D6 - |"
                   "D6 - - - Bb5 - G5 - | E5 - G5 - Bb5 - C6 - | A5 - - - G5 - Bb5 - | A5 - - - C#6 - E6 -";

inline Song sweetToothAlarm() {
  return {"Sweet Tooth Alarm", 140, "D minor", bossSync, &alarm, {
      {8, gridA, &sweetAlarm, KICK | PERC | BASS | PAD | ARP | FILL | CRASH, {},
       "A4 - - - - - - - | Bb4 - - - - - - - | G4 - - - - - - - | A4 - - - G4 - - - |"
       "A4 - - - - - - - | Bb4 - - - - - - - | Bb4 - - - - - - - | A4 - - - C#5 - - -"},
      {8, gridB, &sweetAlarm, KICK | PERC | BASS | PAD | ARP | COUNTER | FILL, {},
       "F4 - - - - - - - | E4 - - - - - - - | E4 - - - - - - - | F4 - - - - - - - |"
       "F4 - - - - - - - | E4 - - - - - - - | E4 - - - G4 - - - | A4 - - - C#5 - - -"},
  }};
}

inline Song gumballVolley() {
  constexpr std::string_view serve = "D5 F5 A5 . . . . . | D5 F5 Bb5 . . . . . | E5 G5 C6 . . . . . | C#6 - A5 - E5 - G5 - |"
                                     "F5 A5 D6 . . . . . | F5 Bb5 D6 . . . . . | G5 Bb5 D6 . . . . . | E6 - C#6 - A5 - . .",
                             back = ". . . . A5 F5 D5 . | . . . . Bb5 F5 D5 . | . . . . C6 G5 E5 . | . . . . . . . . |"
                                    ". . . . D6 A5 F5 . | . . . . D6 Bb5 F5 . | . . . . F6 D6 Bb5 . | . . . . . . G5 E5";
  return {"Gumball Volley", 140, "D minor", bossSync, &rally, {
      {8, gridA, &volley, BAND | LEAD | COUNTER, serve, back},
      {8, gridB, &volley, BAND | PAD | LEAD | ARP, gumballTheme},
      {8, gridA, &volley, BAND | LEAD | COUNTER | HARMONY, serve, back},
      {8, gridB, &volley, FULL | DOUBLE, gumballTheme},
  }};
}

inline Song sugarRushSpiral() {
  constexpr std::string_view climb = "F5 - - - A5 - - - | Bb5 - - - D6 - - - | C6 - - - E6 - - - | C#6 - - - - - - - |"
                                     "D6 - - - A5 - F5 - | D6 - - - Bb5 - F5 - | Bb5 - - - G5 - D5 - | E5 - - - C#5 - - -",
                             turn = "A5 - - - F5 - D5 - | G5 - - - E5 - C5 - | C6 - - - A5 - E5 - | F5 - - - - - - - |"
                                    "Bb5 - - - D6 - - - | C6 - - - Bb5 - G5 - | A5 - - - Bb5 - - - | C#6 - - - - - . .";
  return {"Sugar Rush Spiral", 140, "D minor", bossSync, &pop, {
      {8, gridA, &spiral, BAND | ARP | LEAD, climb},
      {8, gridB, &spiral, BAND | ARP | PAD | LEAD, turn},
      {8, gridA, &spiral, BAND | ARP | LEAD | DOUBLE, climb},
      {8, gridB, &spiral, BAND | ARP | PAD | LEAD | HARMONY | RISE, turn},
  }};
}

inline Song jawbreakerJam() {
  constexpr std::string_view chomp = "D5 - - F5 - - A5 - | D5 - - F5 - - Bb5 - | E5 - - G5 - - C6 - | C#6 - - A5 - - E5 G5 |"
                                     "F5 - - A5 - - D6 - | F5 - - Bb5 - - D6 - | G5 - - Bb5 - - D6 - | E6 - - C#6 - - A5 -",
                             grind = "D2 - . D2 F2 . D3 C3 | Bb1 - . Bb1 D2 . Bb2 A2 | C2 - . C2 E2 . C3 Bb2 | A1 - . A1 C#2 . E2 G2 |"
                                     "D2 - . D2 F2 . D3 C3 | Bb1 - . Bb1 D2 . Bb2 A2 | G1 - . G1 Bb1 . G2 F2 | A1 - . A1 C#2 . E2 C#2",
                             grindB = "Bb1 - . Bb1 F2 . Bb2 . | C2 - . C2 G2 . C3 . | A1 - . A1 E2 . A2 . | D2 - . D2 A2 . D3 . |"
                                      "G1 - . G1 D2 . G2 . | C2 - . C2 G2 . Bb2 . | F2 - . F2 E2 - . . | A1 - . A1 C#2 . E2 G2",
                             anthem = "D5 - F5 - | E5 - G5 - | A5 - - G5 | F5 - - - | Bb5 - D6 - | C6 - Bb5 - | A5 - G5 - | A5 - C#6 -";
  return {"Jawbreaker Jam", 140, "D minor", bossSync, &jawbreaker, {
      {8, gridA, &jam, DRUMS | BASS | COMP | LEAD, chomp, {}, grind},
      {8, gridB, &jam, DRUMS | BASS | PAD | LEAD, anthem, {}, grindB},
      {8, gridA, &jam, DRUMS | BASS | COMP | LEAD | HARMONY, chomp, {}, grind},
      {8, gridB, &jam, DRUMS | BASS | PAD | COMP | LEAD | DOUBLE, anthem, {}, grindB},
  }};
}

inline Song pinballPanic() {
  constexpr std::string_view bumpers = "D6 A5 F5 A5 D6 A5 F5 A5 | D6 Bb5 F5 Bb5 D6 Bb5 F5 Bb5 | E6 C6 G5 C6 E6 C6 G5 C6 | E6 C#6 A5 C#6 E6 C#6 G5 E5 |"
                                       "F6 D6 A5 D6 F6 D6 A5 D6 | F6 D6 Bb5 D6 F6 D6 Bb5 D6 | D6 Bb5 G5 Bb5 D6 Bb5 G5 F5 | E6 - C#6 - A5 - . .";
  return {"Pinball Panic", 150, "D minor", bossSync, &arcade, {
      {8, gridA, &pinball, BAND | ARP | LEAD, bumpers},
      {8, gridB, &pinball, FULL | DOUBLE | HARMONY, gumballTheme},
      {8, gridA, &pinball, BAND | PAD | LEAD | HARMONY, bumpers},
      {8, gridB, &pinball, FULL | DOUBLE | RISE, gumballTheme},
  }, 4, true};
}

inline Song sweetVictoryLap() {
  return {"Sweet Victory Lap", 140, "F major", 0, &pop, {
      {8, "F | G/F | Dm7 | Bbmaj7 | F | G/F | Bbmaj7 | C7sus4 C7", &candyPop, FULL | DOUBLE,
       "C5 F5 G5 A5 - - - - | B5 - A5 - G5 - D5 - | F5 - D5 - F5 A5 - - | A5 - G5 - F5 - - - |"
       "C5 F5 G5 A5 - - C6 - | D6 - B5 - G5 - - - | F5 - G5 - A5 - Bb5 - | C6 - - - - - . .",
       "A4 - - - | B4 - - - | A4 - - - | A4 - - - | A4 - - - | B4 - - - | D5 - - - | G4 - - -"},
  }};
}

}  // namespace opus::candy
