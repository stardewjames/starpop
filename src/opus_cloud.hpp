// Opus — Stage 2, Cloud Concert: a sky-high concert hall at 120 BPM in B-flat, G minor and
// E-flat. The Maestro conducts his own four movements beat by beat (Audio.pulse), so each
// starts on its own downbeat and is written to stay clear when he speeds up: the Crescendo
// races from 138 to 200 BPM, so it keeps its lines in eighths and quarters.
#pragma once
#include "opus_grooves.hpp"

namespace opus::cloud {
using namespace groove;

inline const Palette concert = [] {
  Palette p;
  p.lead = Patch::Flute; p.counter = Patch::Brass; p.twin = Patch::Chime;
  p.comp = Patch::Piano; p.pad = Patch::Strings; p.arp = Patch::Pluck; p.bass = Patch::Bass;
  p.leadGain = .67f; p.counterGain = .40f; p.twinGain = .27f; p.compGain = .19f;
  p.padGain = .15f; p.arpGain = .23f; p.bassGain = .71f; p.drumGain = .67f;
  return p;
}();

inline const Palette funk = [] {
  Palette p = concert;
  p.lead = Patch::Brass; p.counter = Patch::Organ; p.comp = Patch::Keys; p.bass = Patch::SlapBass;
  p.leadGain = .61f; p.counterGain = .35f; p.compGain = .20f; p.bassGain = .60f; p.drumGain = .76f;
  return p;
}();

inline const Palette hush = [] {
  Palette p = concert;
  p.arp = Patch::Strings; p.bass = Patch::SubBass; p.counter = Patch::Brass;
  p.arpGain = .12f; p.arpShift = 0; p.padGain = .16f; p.bassGain = .63f; p.counterGain = .37f;
  return p;
}();

inline const Palette orchestra = [] {
  Palette p = concert;
  p.lead = Patch::Brass; p.counter = Patch::Flute; p.comp = Patch::Strings; p.pad = Patch::Organ;
  p.bass = Patch::SubBass; p.leadGain = .67f; p.counterGain = .53f; p.compGain = .12f;
  p.padGain = .09f; p.drumGain = .78f;
  return p;
}();

inline const Palette rolls = [] {
  Palette p = concert;
  p.lead = Patch::Lead; p.counter = Patch::Strings; p.arp = Patch::Piano; p.bass = Patch::SubBass;
  p.leadGain = .59f; p.counterGain = .29f; p.arpGain = .21f; p.arpShift = 0; p.compGain = .20f;
  p.drumGain = .74f;
  return p;
}();

inline const Palette syncopated = [] {
  Palette p = funk;
  p.lead = Patch::Organ; p.counter = Patch::Brass; p.leadGain = .59f; p.counterGain = .40f;
  return p;
}();

inline const Palette finale = [] {
  Palette p = concert;
  p.lead = Patch::Lead; p.counter = Patch::Brass; p.comp = Patch::Strings; p.pad = Patch::Organ;
  p.bass = Patch::SubBass; p.leadGain = .59f; p.counterGain = .40f; p.compGain = .12f;
  p.padGain = .08f; p.arpGain = .19f; p.drumGain = .81f;
  return p;
}();

// ---- Flight -------------------------------------------------------------------------------

inline Song stratusSoundcheck() {
  constexpr std::string_view tuneUp = "Bbmaj7 | Gm7 | Cm7 | F7",
                             verse = "Bbmaj7 | Gm7 | Cm7 | F7 | Bbmaj7 | Gm7 | Cm7 | F7",
                             bridge = "Ebmaj7 | Dm7 | Cm7 | F7sus4 F7 | Ebmaj7 | Dm7 G7 | Cm7 F7 | Bb6",
                             air = "D5 - - Eb5 D5 - C5 - | Bb4 - - - D5 - F5 - | G5 - - F5 Eb5 - - - | A4 - - - C5 - Eb5 - |"
                                   "D5 - - Eb5 D5 - C5 - | Bb4 - D5 - G5 - - - | Bb5 - - A5 G5 - Eb5 - | F5 - - - - - . .",
                             rise = "G5 - - - Bb5 - - - | A5 - - - F5 - - - | G5 - - - Eb5 - - - | F5 - - - A5 - - - |"
                                    "G5 - Bb5 - D6 - - - | C6 - - - B5 - - - | Bb5 - - - A5 - - - | Bb5 - - - - - . .",
                             horns = "Bb4 - - - | C5 - - - | Eb5 - - - | Eb5 - - - | Bb4 - - - | F4 - G4 - | G4 - F4 - | D5 - - -";
  return {"Stratus Soundcheck", 120, "Bb major", 0, &concert, {
      {4, tuneUp, &stratus, ARP | PAD},
      {4, tuneUp, &stratus, ARP | PAD | BASS | KICK | HATS | CRASH | FILL},
      {8, verse, &stratus, BAND | ARP | LEAD, air},
      {8, bridge, &stratus, FULL, rise, horns},
      {8, verse, &stratus, FULL | HARMONY | DOUBLE, air},
  }};
}

inline Song cumulusFunkParade() {
  constexpr std::string_view riffChords = "Gm9 | C9 | Gm9 | C9 | Gm9 | C9 | Ebmaj7 | D7",
                             bridge = "Cm7 | F7 | Bbmaj7 | Ebmaj7 | Am7b5 | D7 | Gm7 | D7sus4 D7",
                             riff = "D5 . . Bb4 . C5 D5 . | E5 . . D5 . C5 Bb4 . | D5 . . Bb4 . C5 D5 F5 | G5 - E5 . D5 . . . |"
                                    "D5 . . Bb4 . C5 D5 . | E5 . . D5 . C5 Bb4 . | G5 - - - Bb5 - G5 - | F#5 - - - A5 - C6 -",
                             strut = "Eb5 - - - G5 - Bb5 - | A5 - - - F5 - Eb5 - | D5 - - - F5 - A5 - | G5 - - - - - . . |"
                                     "C6 - - - A5 - Eb5 - | F#5 - - - A5 - - - | Bb5 - - - G5 - D5 - | G5 - - - F#5 - - -",
                             guide = "F4 - - - | E4 - - - | F4 - - - | E4 - - - | F4 - - - | E4 - - - | D4 - - - | C4 - - -";
  return {"Cumulus Funk Parade", 120, "G minor", 0, &funk, {
      {4, "Gm9 | C9 | Gm9 | C9", &cumulus, BAND},
      {8, riffChords, &cumulus, BAND | LEAD, riff},
      {8, riffChords, &cumulus, BAND | LEAD | COUNTER | HARMONY, riff, guide},
      {8, bridge, &cumulus, BAND | PAD | LEAD | DOUBLE, strut},
      {4, "Gm9 | C9 | Gm9 | D7", &cumulus, BAND | LEAD | COUNTER,
       "D5 . . Bb4 . C5 D5 . | E5 . . D5 . C5 Bb4 . | D5 . . Bb4 . C5 D5 F5 | F#5 - - - A5 - C6 -", "F4 - - - | E4 - - - | F4 - - - | C4 - - -"},
  }};
}

inline Song silverLiningSerenade() {
  constexpr std::string_view verse = "Ebmaj7 | Bb/D | Cm7 | Gm7 | Abmaj7 | Eb/G | Fm7 | Bb7sus4 Bb7",
                             build = "Abmaj7 | Bb | Gm7 | Cm7 | Fm7 | Bb/Ab | Gm7 C7 | Fm7 Bb7",
                             anthem = "Ebmaj7 | Bb/D | Cm7 | Abmaj7 | Eb/Bb | Fm7 | Abmaj7 Bb7 | Eb",
                             hymn = "Bb4 - Eb5 - G5 - - - | F5 - - - D5 - - - | Eb5 - - - G5 - Bb5 - | Bb5 - - - G5 - F5 - |"
                                    "C6 - - - Eb6 - - - | Bb5 - - - G5 - - - | Ab5 - - - F5 - C5 - | Eb5 - - - D5 - - -",
                             climb = "Eb5 - - - C5 - Eb5 - | F5 - - - D5 - F5 - | G5 - - - Bb5 - D6 - | Eb6 - - - - - . . |"
                                     "C6 - - - Ab5 - F5 - | D6 - - - Bb5 - F5 - | D6 - Bb5 - G5 - E5 - | C6 - Ab5 - F5 - D5 -",
                             glory = "G5 - Bb5 - Eb6 - D6 - | D6 - - - F5 - Bb5 - | C6 - - - Bb5 - G5 - | Ab5 - - - C6 - Eb6 - |"
                                     "Eb6 - - - Bb5 - G5 - | Ab5 - - - F5 - C6 - | C6 - Eb6 - D6 - F6 - | Eb6 - - - - - . .",
                             horns = "Eb5 - - - | D5 - - - | Eb5 - - - | C5 - - - | Bb4 - - - | C5 - - - | Eb5 - D5 - | Eb5 - - -";
  return {"Silver Lining Serenade", 120, "Eb major", 0, &concert, {
      {8, verse, &serenade, KICK | SNARE | HATS | BASS | COMP | ARP | PAD | LEAD | CRASH, hymn},
      {8, build, &serenade, BAND | ARP | PAD | LEAD | RISE, climb},
      {8, anthem, &soar, FULL | DOUBLE, glory, horns},
      {8, anthem, &soar, FULL | HARMONY | DOUBLE, glory, horns},
  }};
}

inline Song lightsDownBatonUp() {
  return {"Lights Down, Baton Up", 120, "G minor", 0, &hush, {
      {8, "Gm | Ebmaj7 | Cm | D7 | Gm | Eb | Am7b5 | D7", &baton,
       KICK | PERC | BASS | PAD | ARP | COUNTER | CRASH | FILL, {},
       "D4 - - - - - - - | Eb4 - - - - - - - | Eb4 - - - - - - - | D4 - - - F#4 - - - |"
       "G4 - - - - - - - | G4 - - - - - - - | G4 - - - - - - - | F#4 - - - A4 - - -"},
  }};
}

// ---- The Maestro --------------------------------------------------------------------------

inline Song grandOverture() {
  constexpr std::string_view a = "Bb | Eb/Bb | Bb | F | Gm | Eb | Cm7 | F",
                             b = "Eb | F | Dm7 | Gm | Cm7 | F/Eb | Bb/D Eb | F7sus4 F7",
                             fanfare = "Bb4 - - D5 F5 - - - | G5 - - - Eb5 - - - | F5 - D5 - Bb4 - D5 - | C5 - - - A4 - C5 - |"
                                       "D5 - - G5 Bb5 - - - | Bb5 - - - G5 - Eb5 - | C5 - Eb5 - G5 - Bb5 - | A5 - - - - - . .",
                             answer = "G5 - - - Bb5 - Eb6 - | C6 - - - A5 - F5 - | D5 - F5 - A5 - C6 - | Bb5 - - - G5 - - - |"
                                      "Eb6 - - - C6 - G5 - | A5 - - - C6 - F5 - | F5 - Bb5 - G5 - Bb5 - | Bb5 - - - A5 - - -",
                             flutes = ". . . . . . F5 G5 | Bb5 - . . . . . . | . . . . . . F5 G5 | A5 - . . . . . . |"
                                      ". . . . . . A5 Bb5 | G5 - . . . . . . | . . . . . . D5 Eb5 | F5 - - - - - . .";
  return {"Maestro I: Grand Overture", 120, "Bb major", 0, &orchestra, {
      {8, a, &overture, DRUMS | BASS | COMP | PAD | LEAD, fanfare},
      {8, b, &overture, DRUMS | BASS | COMP | PAD | ARP | LEAD, answer},
      {8, a, &overture, DRUMS | BASS | COMP | PAD | ARP | LEAD | COUNTER | HARMONY, fanfare, flutes},
      {8, b, &overture, DRUMS | BASS | COMP | PAD | ARP | LEAD | DOUBLE, answer},
  }};
}

inline Song pianoRollRhapsody() {
  constexpr std::string_view a = "Gm | Eb | Cm | D7 | Gm | Bb/F | Eb | D7",
                             b = "Cm | Gm/Bb | Am7b5 | D7 | Ebmaj7 | Cm7 | Am7b5 | D7",
                             theme = "D5 - G5 - Bb5 - D6 - | G5 - - - Eb5 - G5 - | C6 - - - Bb5 - G5 - | F#5 - - - A5 - C6 - |"
                                     "Bb5 - - - G5 - D5 - | F5 - - - D5 - Bb4 - | Eb5 - - - G5 - Bb5 - | A5 - - - F#5 - D5 -",
                             turn = "Eb5 - - - G5 - C6 - | D6 - - - Bb5 - G5 - | C6 - - - A5 - Eb5 - | D5 - F#5 - A5 - C6 - |"
                                    "Bb5 - - - G5 - D5 - | Eb5 - - - G5 - Bb5 - | C6 - - - Eb6 - - - | D6 - - - C6 - A5 -",
                             strings = "G4 - - - | G4 - - - | G4 - - - | F#4 - - - | G4 - - - | F4 - - - | G4 - - - | F#4 - - -";
  return {"Maestro II: Piano Roll Rhapsody", 128.57, "G minor", 0, &rolls, {
      {8, a, &pianoRoll, BAND | ARP, {}},
      {8, a, &pianoRoll, BAND | ARP | LEAD, theme},
      {8, b, &pianoRoll, BAND | ARP | PAD | LEAD, turn},
      {8, a, &pianoRoll, BAND | ARP | LEAD | COUNTER | DOUBLE, theme, strings},
      {8, b, &pianoRoll, BAND | ARP | PAD | LEAD | HARMONY, turn},
  }};
}

inline Song offbeatOpera() {
  constexpr std::string_view a = "Cm9 | F9 | Cm9 | F9 | Abmaj7 | G7 | Cm9 | G7",
                             b = "Fm9 | Bb9 | Ebmaj7 | Abmaj7 | Dm7b5 | G7 | Cm9 | G7sus4 G7",
                             hook = ". Eb5 . G5 . Bb5 . G5 | . A5 . G5 . Eb5 . C5 | . Eb5 . G5 . Bb5 . D6 | . C6 - A5 . G5 - . |"
                                    ". C6 . Eb6 . G5 . Ab5 | . B5 . D6 . F5 . G5 | . G5 . Eb5 . D5 . C5 | . B4 . D5 . F5 . G5",
                             lean = "Ab5 - - C6 - - Eb6 - | D6 - - C6 - - Ab5 - | G5 - - Bb5 - - D6 - | C6 - - - - - . . |"
                                    "F5 - - Ab5 - - C6 - | B5 - - D6 - - F6 - | Eb6 - - D6 - - C6 - | C6 - - - B5 - - -",
                             stabs = ". . . . . . G4 . | . . . . . . A4 . | . . . . . . G4 . | . . . . . . A4 . |"
                                     ". . . . . . G4 . | . . . . . . F4 . | . . . . . . G4 . | . . . . . . F4 .";
  return {"Maestro III: Offbeat Opera", 128.57, "C minor", 0, &syncopated, {
      {8, a, &offbeat, BAND | LEAD, hook},
      {8, b, &offbeat, BAND | PAD | LEAD, lean},
      {8, a, &offbeat, BAND | LEAD | COUNTER | DOUBLE, hook, stabs},
      {8, b, &offbeat, BAND | PAD | LEAD | HARMONY, lean},
  }};
}

inline Song crescendoWithoutEnd() {
  constexpr std::string_view dance = "G5 - A5 - Bb5 - G5 - | F#5 - - - D5 - - - | G5 - A5 - Bb5 - C6 - | D6 - - - A5 - - - |"
                                     "Eb6 - D6 - C6 - G5 - | Bb5 - A5 - G5 - D5 - | F#5 - A5 - C6 - A5 - | G5 - - - - - . .",
                             brass = "Bb4 - - - | A4 - - - | Bb4 - - - | A4 - - - | G4 - - - | G4 - - - | A4 - - - | G4 - - -";
  return {"Maestro IV: Crescendo Without End", 200, "G minor", 0, &finale, {
      {4, "Gm | D7 | Gm | D7", &crescendo, KICK | PAD | ARP | CRASH},
      {4, "Cm | Gm | D7 | Gm", &crescendo, KICK | SNARE | BASS | PAD | ARP | COUNTER | FILL, {}, "G4 - - - | G4 - - - | A4 - - - | Bb4 - - -"},
      {8, "Gm | D7 | Gm | D7 | Cm | Gm | D7 | Gm", &crescendo, FULL | HARMONY, dance, brass},
      {8, "Gm | D7 | Gm | D7 | Cm | Gm | D7 | Gm", &crescendo, FULL | DOUBLE | RISE, dance, brass},
  }};
}

inline Song standingOvation() {
  return {"Standing Ovation", 120, "Bb major", 0, &concert, {
      {8, "Bb | C/Bb | Gm7 | Ebmaj7 | Bb | C/Bb | Ebmaj7 | F7sus4 F7", &ovation, FULL | DOUBLE,
       "F4 Bb4 C5 D5 - - - - | E5 - D5 - C5 - G4 - | Bb4 - G4 - Bb4 D5 - - | D5 - C5 - Bb4 - - - |"
       "F4 Bb4 C5 D5 - - F5 - | G5 - E5 - C5 - - - | Bb4 - C5 - D5 - Eb5 - | F5 - - - - - . .",
       "D4 - - - | E4 - - - | D4 - - - | D4 - - - | D4 - - - | E4 - - - | G4 - - - | Eb4 - - -"},
  }};
}

}  // namespace opus::cloud
