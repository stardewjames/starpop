// Opus — title, records, victory and defeat. The sunrise motif (sol-do-re-mi, then the raised
// fourth that gives it its sunrise glow) opens the title and returns in every stage clear.
#pragma once
#include "opus_grooves.hpp"

namespace opus::menus {
using namespace groove;

inline const Palette sunrisePal = [] {
  Palette p;
  p.lead = Patch::Lead; p.counter = Patch::Flute; p.twin = Patch::Chime;
  p.comp = Patch::Piano; p.pad = Patch::Strings; p.arp = Patch::Pluck; p.bass = Patch::SubBass;
  p.leadGain = .67f; p.counterGain = .56f; p.twinGain = .27f; p.compGain = .17f;
  p.padGain = .15f; p.arpGain = .23f; p.bassGain = .63f; p.drumGain = .69f;
  return p;
}();

inline const Palette loungePal = [] {
  Palette p;
  p.lead = Patch::Bell; p.counter = Patch::Flute; p.twin = Patch::Chime;
  p.comp = Patch::Keys; p.pad = Patch::Pad; p.arp = Patch::Pluck; p.bass = Patch::Bass;
  p.leadGain = .69f; p.counterGain = .45f; p.compGain = .20f; p.padGain = .11f;
  p.bassGain = .71f; p.drumGain = .62f; p.strum = .06f; p.keysLow = 53;
  return p;
}();

inline const Palette paradePal = [] {
  Palette p;
  p.lead = Patch::Brass; p.counter = Patch::Flute; p.twin = Patch::Chime;
  p.comp = Patch::Piano; p.pad = Patch::Strings; p.arp = Patch::Pluck; p.bass = Patch::SubBass;
  p.leadGain = .69f; p.counterGain = .53f; p.twinGain = .29f; p.compGain = .17f;
  p.padGain = .15f; p.arpGain = .21f; p.bassGain = .67f; p.drumGain = .76f;
  return p;
}();

inline const Palette musicBoxPal = [] {
  Palette p;
  p.lead = Patch::Chime; p.counter = Patch::Flute; p.twin = Patch::Bell;
  p.comp = Patch::Keys; p.pad = Patch::Pad; p.arp = Patch::Bell; p.bass = Patch::Bass;
  p.leadGain = .67f; p.counterGain = .48f; p.twinGain = .24f; p.padGain = .16f;
  p.arpGain = .17f; p.bassGain = .48f; p.drumGain = .50f; p.arpShift = 12;
  return p;
}();

// Shared by the title and the victory reprise.
inline constexpr std::string_view
    sunVerse = "Dmaj7 | E/D | Bm7 | Gmaj7 | Dmaj7 | E/D | Gmaj7 | A7sus4 A7",
    sunMotif = "A4 D5 E5 F#5 - - - - | G#5 - F#5 - E5 - B4 - | D5 - B4 - D5 F#5 - - | F#5 - E5 - D5 - - - |"
               "A4 D5 E5 F#5 - - A5 - | B5 - G#5 - E5 - - - | D5 - E5 - F#5 - G5 - | A5 - - - G5 - E5 -",
    sunChorus = "Gmaj7 | A/G | F#m7 | Bm7 | Gmaj7 | A/G | Bm7 E7 | A7sus4 A7",
    sunHook = "F#5 - G5 - A5 - B5 - | C#6 - B5 A5 - - E5 - | A5 - - F#5 E5 - C#5 - | D5 - - - . E5 F#5 A5 |"
              "B5 - - A5 B5 - D6 - | C#6 - - B5 A5 - E5 - | F#5 - D5 - G#5 - E5 - | A5 - - - - - . .";

inline Song firstLight() {
  constexpr std::string_view dusk = "Bm7 | G | D/F# | Em7 | Bm7 | G | Em7 | A7sus4";
  constexpr std::string_view duskLine =
      "F#5 - - - E5 - D5 - | B4 - - - D5 - G5 - | F#5 - - - A5 - - - | G5 - - - E5 - D5 - |"
      "D5 - - C#5 D5 - F#5 - | B5 - - - A5 - G5 - | E5 - G5 - B5 - - - | A5 - - - - - . .";
  return {"First Light", 112, "D major", 0, &sunrisePal, {
      {4, "Dmaj7 | E/D | Dmaj7 | E/D", &dawn, PAD | ARP | HATS | CRASH, {}, "A4 D5 E5 F#5 - - - - | G#5 - - - - - . ."},
      {8, sunVerse, &sunrise, BAND | ARP | LEAD | PAD, sunMotif},
      {8, sunChorus, &sunrise, FULL | DOUBLE, sunHook},
      {8, dusk, &dawn, BASS | PAD | ARP | COUNTER | HATS | PERC | RISE, {}, duskLine},
      {8, sunVerse, &sunrise, FULL | HARMONY, sunMotif},
      {8, sunChorus, &sunrise, FULL | HARMONY | DOUBLE, sunHook},
  }};
}

inline Song afterglowArcade() {
  constexpr std::string_view chordsA = "Amaj7 | F#m7 | Bm7 | E7 | C#m7 | F#7 | Bm7 | E7",
                             chordsB = "Dmaj7 | Dm6 | C#m7 | F#7 | Bm7 | E7 | Amaj7 F#m7 | Bm7 E7",
                             tuneA = "C#5 - E5 - G#5 - - E5 | A5 - - - F#5 - E5 - | . D5 F#5 A5 - - F#5 - | G#5 - - - E5 - D5 - |"
                                     "C#5 - E5 - G#5 - B5 - | A#5 - - - F#5 - E5 - | D5 - - - A4 - B4 - | B4 - - - G#4 - - -",
                             tuneB = "F#5 - - - A5 - C#6 - | F5 - - - D5 - B4 - | E5 - - - G#5 - B5 - | A#5 - - G#5 F#5 - E5 - |"
                                     "D5 - F#5 - A5 - F#5 - | G#5 - - - B5 - D6 - | C#6 - - - A5 - - - | B5 - A5 - G#5 - E5 -",
                             sigh = "E4 - - - - - - - | E4 - - - - - - - | D4 - - - - - - - | D4 - - - - - - - |"
                                    "E4 - - - - - - - | E4 - - - - - - - | D4 - - - - - - - | D4 - - - G#4 - - -";
  return {"Afterglow Arcade", 92, "A major", 0, &loungePal, {
      {8, chordsA, &lounge, BAND | LEAD, tuneA},
      {8, chordsB, &lounge, BAND | LEAD | PAD, tuneB},
      {8, chordsA, &lounge, BAND | LEAD | COUNTER, tuneA, sigh},
      {8, chordsB, &lounge, BAND | LEAD | PAD | HARMONY, tuneB},
  }};
}

inline Song endlessDaylight() {
  constexpr std::string_view hymn = "D | A/C# | Bm | G | D/F# | G | Em7 A7 | D",
                             hymnLine = "A5 - - - F#5 - D5 - | E5 - - - C#5 - A4 - | B4 - D5 - F#5 - B5 - | B5 - - - A5 - G5 - |"
                                        "F#5 - - - A5 - D6 - | D6 - - - B5 - G5 - | G5 - B5 - A5 - C#6 - | D6 - - - - - . .";
  return {"Endless Daylight", 126, "D major", 0, &paradePal, {
      {4, "Dmaj7 | E/D | Gmaj7 | A7sus4 A7", &parade, BAND | PAD | LEAD | DOUBLE,
       "A4 D5 E5 F#5 - - - - | G#5 - F#5 - E5 - B4 - | D5 - E5 - F#5 - G5 - | A5 - - - - - . ."},
      {8, sunChorus, &parade, FULL, sunHook},
      {8, hymn, &parade, FULL | HARMONY, hymnLine},
      {8, sunChorus, &parade, FULL | HARMONY | DOUBLE, sunHook},
      {8, hymn, &parade, FULL | DOUBLE | RISE, hymnLine},
  }};
}

inline Song insertCoin() {
  constexpr std::string_view chordsA = "Bm | Gmaj7 | D/F# | Em7 | Bm | Gmaj7 | Em7 | F#7sus4 F#7",
                             chordsB = "Gmaj7 | A | F#m7 | Bm7 | Gmaj7 | A | D | D",
                             tuneA = "F#5 - - - - - E5 D5 | D5 - - - B4 - - - | A4 - - - D5 - F#5 - | G5 - - - D5 - E5 - |"
                                     "F#5 - - - B5 - - A5 | B5 - - - F#5 - - - | G5 - - - E5 - D5 - | E5 - - - A#4 - - -",
                             tuneB = "B4 - D5 - F#5 - - - | E5 - - - C#5 - - - | A4 - C#5 - E5 - - - | D5 - - - F#5 - - - |"
                                     "G5 - F#5 - D5 - B4 - | C#5 - - - E5 - A5 - | F#5 - - - - - - - | D5 - - - - - . .",
                             hum = "D5 - - - | C#5 - - - | A4 - - - | B4 - - - | D5 - - - | C#5 - - - | A4 - - - | A4 - - -";
  return {"Insert Coin, Little Star", 80, "B minor", 0, &musicBoxPal, {
      {8, chordsA, &musicBox, PAD | ARP | LEAD | BASS, tuneA},
      {8, chordsB, &musicBox, PAD | ARP | LEAD | BASS | PERC, tuneB},
      {8, chordsA, &musicBox, PAD | ARP | LEAD | BASS | PERC | DOUBLE, tuneA},
      {8, chordsB, &musicBox, PAD | ARP | LEAD | BASS | PERC | COUNTER, tuneB, hum},
  }};
}

}  // namespace opus::menus
