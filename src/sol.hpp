// Sol — original score for STARPOP PANIC!
#pragma once
#include "sol_arrange.hpp"

namespace sol {
// Shared harmonic maps let arrangements exchange at any barline without changing chords.
// Candy: I–vi–IV–V / I6–ii–IV–V. Cloud: C minor with a major-side release.
// Crystal: D minor, with the sharpened seventh held back for the turnaround.
inline constexpr Harmony candy{{
    {36, {55, 60, 64, 74}}, {45, {55, 60, 64, 69}}, {41, {57, 60, 64, 65}}, {43, {55, 59, 62, 64}},
    {40, {55, 60, 64, 72}}, {38, {57, 60, 64, 65}}, {41, {57, 60, 62, 65}}, {43, {55, 59, 62, 65}},
}}, cloud{{
    {36, {55, 58, 62, 63}}, {44, {55, 60, 63, 70}}, {39, {53, 55, 58, 62}}, {46, {53, 55, 60, 62}},
    {41, {56, 60, 63, 67}}, {39, {55, 58, 60, 62}}, {44, {55, 60, 63, 65}}, {43, {53, 59, 62, 68}},
}}, crystal{{
    {38, {57, 60, 64, 65}}, {46, {57, 62, 65, 72}}, {45, {53, 57, 60, 67}}, {48, {55, 58, 62, 64}},
    {43, {53, 57, 58, 62}}, {41, {53, 57, 62, 64}}, {46, {57, 58, 62, 65}}, {45, {55, 57, 61, 64}},
}}, concert{{
    {36, {55, 60, 64, 67}}, {43, {55, 59, 62, 65}}, {36, {55, 60, 64, 67}}, {43, {55, 59, 62, 65}},
    {45, {55, 60, 64, 69}}, {43, {55, 59, 62, 65}}, {41, {57, 60, 62, 65}}, {36, {55, 60, 64, 74}},
}}, lift{{
    {36, {55, 60, 64, 74}}, {43, {55, 59, 62, 69}}, {45, {55, 60, 64, 69}}, {41, {57, 60, 64, 65}},
    {40, {55, 60, 64, 72}}, {41, {57, 60, 62, 65}}, {43, {55, 59, 62, 65}}, {36, {55, 60, 64, 72}},
}};

inline StageScore candyNebula() {
  constexpr double bpm = 144;
  constexpr int sync = 1;
  return {{
    arrange("Sugar Comet", bpm, sync, candy, bubble, {Patch::Pulse, {
      "E . G A +C ~ A G", "E ~ . G A . +C +B", "A . G E F ~ A .", "G . D E G ~ . -B",
      "E . G A +C ~ +D +E", "+D ~ A . F A +C .", "A ~ G . F E D .", "G . F D -B D G ~",
    }}, {". +C . . E . . .", ". . +E . . G . .", ". +F . . A . C .", ". . . +D . . G ."}),
    arrange("Taffy Switchback", bpm, sync, candy, funk, {Patch::Keys, {
      ". G . E D . C E", "-A . C . E G . E", ". F A . +C A G E", "D ~ . G . -B D F",
      ". G . E +D . +C G", "F A . +C +D . A F", ". +C A . D F A C", "-B . D . F G . .",
    }}, {"C ~ G . . +E . .", ". . A G . . E .", "F ~ . . . +C . .", ". D . . . A . G",
          "C ~ G . . +E . .", ". . . F . . +D .", ". F . . . +C . .", "G . . D . . F G"}),
    arrange("The Sugar Braid", bpm, sync, candy, sugar, {Patch::Pluck, {
      "G E . G +C ~ B G", "A E . G +C B A G", "F A +C A +E ~ +C A", "G B +D B +E ~ +D B",
      "+C E . G +E ~ +D +C", "+D A . F A C D F", "A F . A +D ~ +C A", "B G F D G ~ . D",
    }}, {"C ~ . E . G . .", "A ~ . C . E . .", "F ~ . C . A . .", "G ~ . B . D . .",
          "C ~ . +C . G . .", "D ~ . +D . A . .", "F ~ . +C . A . .", "G ~ . +D . F . ."}),
  },
  arrange("Something in the Syrup", bpm, sync, candy, omen, {Patch::Bell, {
    "C ~ ~ . G . E .", "-A ~ ~ . E . G .", "F ~ ~ . +C . A .", "G ~ ~ . D . B .",
    "+C ~ ~ . G . E .", "D ~ ~ . A . F .", "F ~ ~ . +D . A .", "G ~ . D F . G .",
  }}),
  arrange("Sugar High", 116, 0, lift, coda, {Patch::Bell, {
    "E G A +C ~ G E .", "D G B +D ~ +E +D .", "A +C +E ~ +C A G .", "F A +C ~ ~ . . .",
  }}, {"C ~ G . . . E .", "G ~ B . . . D .", "A ~ E . . . G .", "F ~ C ~ . . . ."}, 4),
  {{
    arrange("Gumball Grande: Paddle Riot", bpm, sync, candy, march, {Patch::Pulse, {
      "C . -G C D E G .", "A . E A G E C .", "F . C F G A +C .", "G . D G A B +D .",
      "+C . G +C +D +E G .", "D . A D E F A .", "A . F A +C +D A .", "G . D F G ~ . -B",
    }}),
    arrange("Gumball Grande: Jawbreaker", bpm, sync, candy, crush, {Patch::Keys, {
      ". E . E G E +C .", ". E . G A . +C A", ". F . A F A +C .", ". D . G B . G D",
      ". E . G +C . +E +D", ". D . F A . +C A", ". F . G A F +D .", ". D F G B A G .",
    }}, {"C . +C . . G . .", "A . +C . . E . .", "F . +C . . A . .", "G . +D . . B . ."}),
    arrange("Gumball Grande: Candy Crossfire", bpm, sync, candy, breakbeat, {Patch::Pluck, {
      "G . E D C . -G C", "+C . A E G . A .", "+C . A F E . F A", "+D . B G A . B .",
      "+E . +D +C G . E G", "+D . +C A F . A .", "+C . A F D . F A", "B . A G F . D G",
    }}, {"E . . G . . +C .", ". E . . +C . . A", "A . . +C . . F .", ". G . . +D . . B",
          "E . . G . . +E .", ". F . . +D . . A", "A . . +C . . +D .", ". G . . +D . . F"}),
    arrange("Gumball Grande: Full Tilt", bpm, sync, candy, sprint, {Patch::Pulse, {
      "C E G A +C ~ G E", "A +C +E +G +E ~ +C A", "F A +C +E +F ~ +E +C", "G B +D +E +G ~ +E +D",
      "+C G +C +D +E ~ +D +C", "A F A +C +D ~ +C A", "F A +D +C A ~ A F", "G B +D +F +G ~ +F +D",
    }}, {". . +C . . E . .", ". . A . . E . .", ". . F . . A . .", ". . G . . B . ."}),
  }}};
}

inline StageScore cloudConcert() {
  constexpr double bpm = 120;
  constexpr int sync = 2;
  return {{
    arrange("Call Above the Clouds", bpm, sync, cloud, swing, {Patch::Keys, {
      "G ~ Bb C +Eb ~ . .", ". . . . Eb C Bb G", "F G Bb ~ +D +Eb . .", ". . . +D +C Bb G F",
      "Ab ~ +C +Eb +G ~ . .", ". . . +Eb +D +C Bb G", "Ab Bb +C +Eb +F ~ . .", ". . +Ab +F +D B G .",
    }}, {". . . . . +Eb +D C", "G ~ Bb C . . . .", ". . . . . +Eb Bb G", "F ~ G Bb . . . .",
          ". . . . . +G +Eb +C", "Bb ~ +C +D . . . .", ". . . . . +F +Eb +C", "G ~ B D . . . ."}),
    arrange("Pocket Full of Sky", bpm, sync, cloud, funk, {Patch::Pluck, {
      ". C Eb . G . Bb .", "Ab . +C . Eb +Eb . F", ". G Bb . +D Bb . G", ". F G Bb . +C +D .",
      "F . Ab . +C . +Eb .", "G . Bb C . +D +Eb .", ". Ab +C . +Eb +F . +Eb", "D . F . Ab F D B",
    }}, {"C . . +D . . Eb .", ". +C . G . . F .", "Eb . . +D . . G .", "Bb . . +D . . F .",
          "F . . +Eb . . C .", "Eb . . +Eb . . D .", "Ab . . +C . . Eb .", "G . . +D . . F ."}),
    arrange("Counterpoint Carousel", bpm, sync, cloud, breakbeat, {Patch::Bell, {
      "C Eb . G Bb . +D .", ". +C Bb . Ab G . Eb", "Eb G . Bb +D . +Eb .", ". +D +C . Bb G . F",
      "F Ab . +C +Eb . +G .", ". +Eb +D . +C Bb . G", "Ab +C . +Eb +F . +Ab .", ". +F +D . B Ab . G",
    }}, {". G Bb . +Eb . +D .", "Ab . . Eb . . +C .", ". Bb +D . +Eb . +G .", "Bb . . F . . +D .",
          ". Ab +C . +Eb . +G .", "Eb . . Bb . . +D .", ". +C +Eb . +F . +Ab .", "G . . D . B . F"}),
  },
  arrange("The Conductor Steps Up", bpm, sync, cloud, omen, {Patch::Keys, {
    "C ~ . Eb G ~ ~ .", "Ab ~ . C Eb ~ ~ .", "Eb ~ . G Bb ~ ~ .", "Bb ~ . F D ~ ~ .",
    "F ~ . Ab C ~ ~ .", "Bb ~ . G Eb ~ ~ .", "Ab ~ . +C +Eb ~ . .", "G ~ . B +D ~ +Ab .",
  }}),
  arrange("Take a Bow", 106, 0, concert, lounge, {Patch::Keys, {
    "E G +C ~ A G E .", "D F G B +D ~ B .", "E G +C ~ +D +E +G .", "+D B G F D ~ ~ .",
    "A +C +E ~ +G +E +C .", "G B +D +F ~ +D B .", "F A +C +D ~ A F .", "E G +C ~ ~ ~ . .",
  }}),
  {{
    // The boss advances these cues on each attack beat, including the accelerando.
    // The first wave quotes Beethoven's Ode to Joy; later waves recast its opening rhythm.
    arrange("Maestro: Overture", 120, 0, concert, march, {Patch::Keys, {
      "E ~ E ~ F ~ G ~", "G ~ F ~ E ~ D ~", "C ~ C ~ D ~ E ~", "E ~ D ~ D ~ ~ ~",
      "E ~ E ~ F ~ G ~", "G ~ F ~ E ~ D ~", "C ~ C ~ D ~ E ~", "D ~ C ~ C ~ ~ ~",
    }}, {"C ~ G ~ C ~ G ~", "G ~ D ~ G ~ B ~", "E ~ G ~ E ~ G ~", "G ~ B ~ F ~ D ~",
          "C ~ A ~ E ~ A ~", "G ~ D ~ B ~ D ~", "F ~ A ~ F ~ A ~", "E ~ G ~ +C ~ ~ ~"}),
    arrange("Maestro: Piano Roll", 900.0 / 7, 0, concert, funk, {Patch::Keys, {
      "E G E . F A G E", "G B F . E G D B", "C E C . D E G E", "D F . D B . G .",
      "E G E . F A G A", "G B F . E G D B", "C F C . D A E C", "D E C . C E G +C",
    }}),
    arrange("Maestro: Pink Syncopation", 900.0 / 7, 0, concert, breakbeat, {Patch::Bell, {
      ". E . E F . G .", ". . G . F E . D", ". C . C D . E .", ". . D B . D F .",
      ". E . E F . G .", ". . G . F E . D", ". C . C D . E .", ". D E . C ~ G .",
    }}, {"G . +C . . E . +C", "D . . G . . B .", "E . G . . +C . G", "G . . . B . . G",
          "A . +C . . E . A", "D . . G . . B .", "F . A . . +C . A", "G . . E . . +C ."}),
    arrange("Maestro: Impossible Tempo", 3600.0 / 26, 0, concert, sprint, {Patch::Pulse, {
      "E +E E G F A G +C", "G +D F B E B D G", "C +C C E D G E +C", "E +D D B D F G B",
      "E +E E A F +C G +E", "G +D F B E B D G", "C +C C F D A E +C", "D G C E C G +C ~",
    }}),
  }}};
}

inline StageScore crystalPalace() {
  constexpr double bpm = 152;
  constexpr int sync = 3;
  return {{
    arrange("Through the Glass Gates", bpm, sync, crystal, glass, {Patch::Bell, {
      "D ~ . A F ~ E .", "F ~ . +C Bb ~ A .", "C ~ . F G ~ A .", "E ~ . G +D ~ +C .",
      "G ~ . +D Bb ~ A .", "+D ~ . +E F ~ A .", "Bb ~ . +D +F ~ +C .", "A ~ . G E ~ C# .",
    }}, {"A . . F . . +D .", "+D . . F . . Bb .", "A . . C . . +C .", "G . . E . . +D .",
          "Bb . . G . . +D .", "A . . F . . +E .", "F . . Bb . . +D .", "G . . E . . C# ."}),
    arrange("Magnet Bank", bpm, sync, crystal, drive, {Patch::Keys, {
      ". A D . F E . A", ". Bb F . +D +C . A", ". A F . G A . +C", ". G E . Bb +C . +D",
      ". Bb G . +D +F . +D", ". A F . +E +D . A", ". Bb F . +D +C . Bb", ". A E . +C# +D . E",
    }}),
    arrange("Prismatic Gauntlet", bpm, sync, crystal, sprint, {Patch::Pluck, {
      "D A +D . +F +E +D A", "Bb F Bb . +D +F +D Bb", "A C F . G A +C A", "G E G . +D +C Bb G",
      "G Bb +D . +F +G +F +D", "F A +D . +E +F +E +D", "Bb +D +F . +E +D +C Bb", "A +C# +E . +G +E +D +C#",
    }}, {". . F . . +C . .", ". . +D . . A . .", ". . C . . G . .", ". . E . . Bb . .",
          ". . G . . Bb . .", ". . A . . +D . .", ". . F . . +D . .", ". . G . . +C# . ."}),
  },
  arrange("A Shape Behind the Mirror", bpm, sync, crystal, omen, {Patch::Bell, {
    "D ~ ~ ~ . +D E .", "Bb ~ ~ ~ . +D F .", "F ~ ~ ~ . +C A .", "C ~ ~ ~ . Bb E .",
    "G ~ ~ ~ . +D Bb .", "F ~ ~ ~ . +E A .", "Bb ~ ~ ~ . +D F .", "A ~ ~ . G . C# .",
  }}),
  arrange("Daylight Through the Shards", 112, 0, crystal, air, {Patch::Bell, {
    "+D ~ +E +F +A ~ +F +E", "+D ~ +C Bb +D ~ F .", "A ~ +C +F +G ~ +F +C", "G ~ E +D +C ~ ~ .",
    "Bb ~ +D +G +F ~ +D Bb", "A ~ +D +E +F ~ +E +D", "Bb ~ +C +D +F ~ +D .", "A ~ G E C# ~ ~ .",
  }}),
  {{
    arrange("Queen Mirra: Throne of Reflections", bpm, sync, crystal, march, {Patch::Pluck, {
      "D ~ A . F E D .", "Bb ~ +D . +F +D Bb .", "F ~ +C . A G F .", "C ~ G . E D C .",
      "G ~ +D . Bb A G .", "F ~ +D . A E F .", "Bb ~ +F . +D +C Bb .", "A ~ +E . +C# G A .",
    }}, {". A ~ . . +D ~ .", ". F ~ . . +D ~ .", ". C ~ . . A ~ .", ". G ~ . . +D ~ ."}),
    arrange("Queen Mirra: Doppelganger", bpm, sync, crystal, breakbeat, {Patch::Pulse, {
      "D . E F . A . +D", "+D . +C Bb . F . Bb", "F . G A . +C . +E", "+D . +C Bb . G . E",
      "G . A Bb . +D . +F", "+F . +E +D . A . F", "Bb . +C +D . +F . +A", "+G . +E +C# . A . E",
    }}, {". +D . +C . F E D", ". Bb . F . Bb +C +D", ". +E . +C . A G F", ". E . G . Bb +C +D",
          ". +F . +D . Bb A G", ". F . A . +D +E +F", ". +A . +F . +D +C Bb", ". E . A . +C# +E +G"}),
    arrange("Queen Mirra: Prism Lock", bpm, sync, crystal, drive, {Patch::Bell, {
      ". A . +D . +E +F ~", ". F . Bb . +C +D ~", ". A . +C . +E +F ~", ". G . Bb . +C +D ~",
      ". Bb . +D . +F +G ~", ". A . +D . +E +F ~", ". F . Bb . +D +F ~", ". A . +C# . +E +G ~",
    }}, {"D ~ . . D ~ . .", "Bb ~ . . Bb ~ . .", "F ~ . . F ~ . .", "C ~ . . C ~ . .",
          "G ~ . . G ~ . .", "F ~ . . F ~ . .", "Bb ~ . . Bb ~ . .", "A ~ . . A ~ . ."}),
    arrange("Queen Mirra: Palace in Pieces", bpm, sync, crystal, crush, {Patch::Pulse, {
      "D F A +D +E +F +E +D", "Bb +D +F +A +F +D +C Bb", "F A +C +E +F +G +F +E", "G Bb +D +C Bb G E .",
      "G Bb +D +F +G +A +G +F", "+D A F A +D +E +F +E", "Bb +D +F +A +Bb +A +F +D", "A +C# +E +G +A +G +E +C#",
    }}, {"A . . F A . . +D", "F . . +D F . . Bb", "C . . A C . . +F", "E . . G E . . +D",
          "D . . Bb D . . +G", "A . . F A . . +F", "F . . +D F . . +Bb", "E . . +C# E . . +A"}),
  }}};
}

inline const Soundtrack pack{
  "sol", "Sol",
  arrange("Pocket Sun", 108, 0, lift, lounge, {Patch::Pluck, {
    "E . G A +C ~ G E", "D ~ G . A . B G", "E . G A +C ~ +E +C", "A ~ G E F ~ . .",
    "E . G A +C ~ +D +E", "+D ~ +C . A . F A", "G . A B +D ~ B G", "E G +C ~ ~ ~ . .",
  }}, {"C ~ . E . . G .", "G ~ . D . . A .", "A ~ . E . . +C .", "F ~ . C . . A .",
        "C ~ . E . . G .", "F ~ . A . . +D .", "G ~ . B . . F .", "C ~ E ~ . . . ."}),
  arrange("High Scores at Sunset", 96, 0, lift, swing, {Patch::Keys, {
    ". E G ~ . +D +C G", ". D F ~ . B A D", ". E G ~ . +C B A", ". F A ~ . +D +C G",
    ". E G ~ . +E +D G", ". F A ~ . +D +C A", ". G B ~ . +D F D", "E G +C ~ ~ . . .",
  }}),
  arrange("We Brought Back the Sun", 124, 0, lift, coda, {Patch::Pulse, {
    "E G A +C ~ +D +E ~", "G A B +D ~ +E +G ~", "A +C +E +G ~ +E +D ~", "F A +C +F ~ +E +C ~",
    "E G +C +E ~ +D +C ~", "F A +D +C ~ A F ~", "G B +D +G ~ +F +D ~", "+E +D +C ~ ~ ~ . .",
  }}, {"C ~ E ~ G ~ +C ~", "G ~ B ~ D ~ +D ~", "A ~ E ~ G ~ +E ~", "F ~ A ~ +C ~ A ~",
        "C ~ G ~ +C ~ E ~", "F ~ A ~ D ~ A ~", "G ~ B ~ F ~ D ~", "E ~ G ~ +C ~ ~ ~"}),
  arrange("One More Credit", 84, 0, cloud, air, {Patch::Bell, {
    "G ~ Eb . D ~ C .", "Eb ~ C . -Bb ~ -Ab .", "G ~ F . D ~ Eb .", "D ~ C . -Bb ~ . .",
    "C ~ Ab . G ~ F .", "Bb ~ G . Eb ~ . .", "Ab ~ Eb . C ~ -Bb .", "G ~ F . D ~ B .",
  }}),
  {candyNebula(), cloudConcert(), crystalPalace()},
};
}  // namespace sol
