// Gemini — bespoke arcade sound effects for STARPOP PANIC!
#pragma once

#include "sfx.hpp"

namespace gemini {
inline int keyBase(const SfxLayers &s, int defaultRoot = 5) {
  const int r = s.audio.activeKeyRoot();
  return r >= 0 ? r : defaultRoot;
}

// Sorted alphabetically by name for binary search.
inline constexpr SfxEffect sfxEffects[] = {
    {"bigboom", 360, [](SfxLayers s, double) {
      s.duck(.34, .72);
      s.sweep(Wave::Sine, 155, 34, .68, .28);
      s.sweep(Wave::Triangle, 280, 48, .34, .14, .010, 0, 1200);
      s.sweep(Wave::Saw, 180, 42, .28, .08, .018, -.16, 900);
      s.dust(3400, .30, .22, 0, -.24);
      s.dust(1850, .58, .18, .048, .28);
      s.dust(820, .52, .14, .11, -.32);
      s.note(Wave::Bell, 72 + keyBase(s), .42, .055, .04, .22, 0, .5, 3.01);
    }},
    {"blink", 105, [](SfxLayers s, double) {
      s.dust(6800, .055, .095, 0, -.26);
      s.sweep(Wave::Triangle, 1820, 460, .072, .095, 0, -.18, 4200);
      s.sweep(Wave::Sine, 380, 1340, .145, .105, .026, .22);
      s.sweep(Wave::Bell, 1240, 1980, .13, .058, .036, .30, 0, .48, 3.0);
    }},
    {"bonk", 90, [](SfxLayers s, double) {
      s.sweep(Wave::Triangle, 210, 380, .058, .15, 0, 0, 2600);
      s.sweep(Wave::Sine, 310, 118, .135, .21, .014);
      s.dust(1400, .034, .11);
      s.note(Wave::Bell, 79, .085, .045, .020, .15, 0, .36, 2.0);
    }},
    {"boom", 64, [](SfxLayers s, double) {
      s.sweep(Wave::Sine, 168, 48, .185, .19);
      s.sweep(Wave::Triangle, 240, 72, .11, .09, .005, 0, 1400);
      s.dust(2900, .055, .14, 0, -.14);
      s.dust(1100, .155, .12, .014, .15);
    }},
    {"chain", 82, [](SfxLayers s, double combo) {
      constexpr int deg[] = {0, 2, 4, 7, 9, 12, 14, 16, 19};
      const int idx = static_cast<int>(std::clamp(combo, 1.0, 9.0)) - 1;
      const int pitch = 60 + keyBase(s) + deg[idx];
      s.note(Wave::Sine, pitch, .095, .090, 0, -.18, 0, .38, 3.98);
      s.note(Wave::Bell, pitch + 12, .18, .072, .032, .22, 0, .48, 3.01);
      if (idx >= 3) s.note(Wave::Bell, pitch + 7, .16, .048, .058, -.24, 0, .42, 2.0);
    }},
    {"coin", 85, [](SfxLayers s, double) {
      const int root = 72 + keyBase(s);
      s.note(Wave::Bell, root + 7, .052, .068, 0, -.10, 0, .44, 2.0);
      s.note(Wave::Bell, root + 12, .145, .082, .042, .14, 0, .50, 3.01);
    }},
    {"confirm", 95, [](SfxLayers s, double) {
      const int root = 60 + keyBase(s);
      s.dust(3200, .018, .042);
      s.note(Wave::Triangle, root, .062, .090, 0, -.14, 3400);
      s.note(Wave::Triangle, root + 7, .085, .088, .036, .10, 3800);
      s.note(Wave::Bell, root + 12, .155, .072, .066, .18, 0, .45, 2.0);
    }},
    {"dice", 42, [](SfxLayers s, double face) {
      s.dust(1800 + 260 * face, .018, .072, 0, -.12);
      s.sweep(Wave::Sine, 540 + 88 * face, 390 + 36 * face, .034, .078, 0, .06, 0, .36, 3.98);
      s.dust(1350, .022, .042, .016, .14);
    }},
    {"die", 400, [](SfxLayers s, double) {
      s.duck(.42, .72);
      s.dust(4800, .15, .19, 0, -.20);
      s.sweep(Wave::Saw, 420, 74, .38, .11, 0, 0, 2400);
      s.sweep(Wave::Sine, 185, 38, .66, .24);
      s.note(Wave::Bell, 68, .38, .082, .09, -.26, 0, .50, 2.73);
      s.note(Wave::Triangle, 63, .34, .076, .20, .24, 1800);
      s.note(Wave::Sine, 56, .42, .072, .31, 0);
      s.dust(980, .46, .11, .09, .22);
    }},
    {"extend", 280, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.run(Wave::Triangle, {r, r + 4, r + 7, r + 11, r + 12}, .048, .125, .092, 0, -.26, .13);
      s.note(Wave::Sine, r - 12, .36, .105, .240);
      s.note(Wave::Bell, r + 12, .44, .115, .240, -.22, 0, .48, 3.01);
      s.note(Wave::Bell, r + 16, .40, .088, .262, .0, 0, .46, 3.01);
      s.note(Wave::Bell, r + 19, .38, .085, .285, .24, 0, .50, 3.01);
    }},
    {"freeze", 250, [](SfxLayers s, double) {
      s.duck(.22, .38);
      s.dust(7800, .28, .105, 0, -.30);
      s.sweep(Wave::Bell, 2120, 520, .42, .118, 0, .26, 0, .52, 3.01);
      s.sweep(Wave::Sine, 460, 74, .58, .165, .020);
      s.note(Wave::Bell, 89, .30, .062, .09, -.32, 0, .52, 3.01);
      s.note(Wave::Bell, 84, .32, .054, .16, .32, 0, .52, 3.01);
    }},
    {"gate", 170, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s, 6);
      s.dust(2200, .048, .082);
      s.sweep(Wave::Triangle, 230, 134, .16, .13, 0, 0, 1800);
      s.note(Wave::Bell, r + 12, .22, .102, .036, -.30, 0, .50, 3.01);
      s.note(Wave::Bell, r + 7, .28, .096, .094, .30, 0, .50, 3.01);
    }},
    {"gem", 45, [](SfxLayers s, double) {
      static unsigned cycle = 0;
      constexpr int deg[] = {0, 4, 7, 12, 14};
      const int pitch = 72 + keyBase(s) + deg[(cycle++) % 5];
      s.note(Wave::Sine, pitch, .048, .042, 0, -.08);
      s.note(Wave::Bell, pitch + 12, .072, .024, .008, .12, 0, .46, 3.01);
    }},
    {"graze", 56, [](SfxLayers s, double) {
      s.dust(6800, .024, .050, 0, .14);
      s.sweep(Wave::Sine, 1840, 1260, .025, .026, 0, -.14);
    }},
    {"hit", 44, [](SfxLayers s, double) {
      s.sweep(Wave::Triangle, 430, 175, .042, .092, 0, 0, 2600);
      s.dust(2500, .022, .046);
    }},
    {"magnet", 145, [](SfxLayers s, double) {
      s.sweep(Wave::Sine, 78, 212, .32, .13);
      s.sweep(Wave::Triangle, 158, 424, .22, .062, .035, -.20, 2200);
      s.sweep(Wave::Sine, 161, 430, .20, .060, .068, .20);
    }},
    {"nope", 130, [](SfxLayers s, double) {
      s.sweep(Wave::Triangle, 232, 185, .058, .085, 0, -.10, 1600);
      s.sweep(Wave::Triangle, 175, 132, .112, .105, .048, .10, 1400);
    }},
    {"note", 30, [](SfxLayers s, double pitch) {
      const double freq = SfxLayers::hz(pitch);
      s.sweep(Wave::Triangle, freq, freq, .22, .145, 0, -.08, 3800, .38, 2.0);
      s.sweep(Wave::Bell, freq * 2.0, freq * 2.0, .125, .062, .006, .12, 0, .48, 3.01);
    }},
    {"pause", 100, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.dust(1700, .026, .042);
      s.note(Wave::Triangle, r + 14, .085, .088, 0, -.14, 3000);
      s.note(Wave::Sine, r + 7, .155, .098, .046, .14);
    }},
    {"phase", 280, [](SfxLayers s, double phase) {
      const int r = 60 + keyBase(s);
      s.duck(.22, .32);
      s.dust(3800 + phase * 480, .11, .125);
      s.sweep(Wave::Sine, 84 + phase * 12, 158 + phase * 22, .24, .18);
      if (phase <= 0.5) {
        s.note(Wave::Bell, r + 7, .26, .11, .030, -.20, 0, .48, 3.01);
        s.note(Wave::Bell, r + 12, .28, .095, .078, .20, 0, .48, 3.01);
      } else if (phase <= 1.5) {
        s.note(Wave::Triangle, r + 10, .075, .115, .022, -.24, 3400);
        s.note(Wave::Triangle, r + 12, .080, .110, .072, .22, 3600);
        s.note(Wave::Bell, r + 19, .26, .096, .126, 0, 0, .50, 3.01);
      } else if (phase <= 2.5) {
        s.note(Wave::Bell, r + 12, .30, .115, .038, -.26, 0, .50, 3.01);
        s.note(Wave::Bell, r + 15, .30, .105, .054, .26, 0, .50, 3.01);
        s.note(Wave::Bell, r + 19, .34, .095, .110, 0, 0, .50, 3.01);
      } else {
        s.note(Wave::Saw, r, .22, .080, .025, 0, 2600);
        s.sweep(Wave::Triangle, SfxLayers::hz(r + 12), SfxLayers::hz(r + 24), .26, .12, .038, -.22, 4400);
        s.note(Wave::Bell, r + 24, .36, .105, .125, .24, 0, .52, 3.01);
      }
    }},
    {"pop", 70, [](SfxLayers s, double) {
      s.sweep(Wave::Sine, 290, 860, .054, .105);
      s.dust(4600, .035, .072);
      s.sweep(Wave::Bell, 780, 1040, .068, .042, .014, .14, 0, .42, 2.0);
    }},
    {"power", 180, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.run(Wave::Triangle, {r, r + 4, r + 7, r + 12}, .042, .115, .095, 0, -.20, .13);
      s.note(Wave::Bell, r + 19, .26, .092, .135, .20, 0, .50, 3.01);
    }},
    {"reflect", 65, [](SfxLayers s, double) {
      s.sweep(Wave::Triangle, 980, 1740, .042, .098, 0, -.14, 4800);
      s.sweep(Wave::Bell, 1620, 2580, .078, .064, .014, .24, 0, .50, 3.01);
    }},
    {"respawn", 240, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.dust(2600, .11, .068);
      s.sweep(Wave::Sine, 120, 260, .24, .13);
      s.run(Wave::Bell, {r, r + 7, r + 12, r + 16}, .042, .22, .082, .036, -.22, .15);
    }},
    {"resume", 100, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.dust(3400, .022, .040);
      s.note(Wave::Triangle, r + 7, .066, .086, 0, -.14, 3400);
      s.note(Wave::Bell, r + 14, .155, .094, .042, .14, 0, .44, 2.0);
    }},
    {"select", 38, [](SfxLayers s, double) {
      s.dust(3400, .015, .038);
      s.sweep(Wave::Sine, 660, 540, .036, .076, 0, 0, 0, .34, 3.98);
    }},
    {"shatter", 150, [](SfxLayers s, double) {
      s.dust(8200, .16, .15, 0, -.26);
      s.sweep(Wave::Bell, 2120, 820, .22, .12, .008, -.24, 0, .52, 3.01);
      s.sweep(Wave::Bell, 2940, 1360, .18, .098, .024, .34, 0, .52, 3.01);
      s.sweep(Wave::Bell, 3680, 1840, .15, .072, .044, -.12, 0, .52, 3.01);
      s.dust(5600, .24, .090, .034, .26);
    }},
    {"shield", 230, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.sweep(Wave::Triangle, 248, 960, .30, .125, 0, 0, 3800);
      s.sweep(Wave::Sine, 496, 1920, .27, .088, .016, -.30);
      s.sweep(Wave::Sine, 502, 1940, .26, .084, .030, .30);
      s.chord(Wave::Bell, {r + 12, r + 19, r + 24}, .30, .078, .15, .016);
    }},
    {"shot", 58, [](SfxLayers s, double pilot) {
      if (pilot == 1) {  // Luma: dreamy twinkling star trails
        s.sweep(Wave::Sine, 740, 1020, .048, .042, 0, -.12);
        s.sweep(Wave::Bell, 1280, 1140, .048, .022, .008, .12, 0, .42, 3.01);
      } else if (pilot == 2) {  // Zap: crisp neon-plasma zip
        s.sweep(Wave::Pulse, 920, 480, .025, .032, 0, 0, 3800);
        s.sweep(Wave::Triangle, 1260, 780, .034, .032, .004, .08, 4400);
      } else {  // Nova: warm punchy plasma pop
        s.sweep(Wave::Triangle, 580, 310, .044, .048, 0, 0, 2800);
        s.dust(2600, .026, .036, 0, -.12);
      }
    }},
    {"start", 190, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.note(Wave::Sine, r - 12, .30, .13);
      s.run(Wave::Triangle, {r, r + 4, r + 7, r + 12}, .055, .16, .102, .016, -.22, .15);
      s.note(Wave::Bell, r + 16, .30, .098, .210, .22, 0, .50, 3.01);
      s.note(Wave::Bell, r + 19, .28, .084, .232, -.16, 0, .50, 3.01);
    }},
    {"tick", 32, [](SfxLayers s, double accent) {
      s.dust(accent ? 5400 : 3000, .020, accent ? .115 : .076);
      s.sweep(Wave::Sine, accent ? 1020 : 640, accent ? 780 : 480, .026, accent ? .086 : .058, 0, 0, 0, .36, 3.98);
    }},
    {"tink", 65, [](SfxLayers s, double) {
      s.sweep(Wave::Bell, 1680, 1560, .088, .096, 0, 0, 0, .50, 3.01);
      s.dust(4800, .020, .056);
    }},
    {"unfreeze", 180, [](SfxLayers s, double) {
      const int r = 60 + keyBase(s);
      s.dust(5800, .10, .078, .022, .24);
      s.sweep(Wave::Triangle, 230, 820, .25, .11, 0, 0, 4200);
      s.chord(Wave::Bell, {r + 12, r + 16, r + 19}, .26, .076, .085, .018);
    }},
    {"warn", 820, [](SfxLayers s, double) {
      s.duck(.26, .52);
      for (int i = 0; i < 3; ++i) {
        const double time = i * .34;
        s.sweep(Wave::Saw, 392, 392, .135, .092, time, -.16, 2200);
        s.sweep(Wave::Triangle, 587, i == 2 ? 466 : 554, .16, .115, time + .095, .16, 3400);
        s.sweep(Wave::Sine, 118, 62, .18, .125, time);
      }
    }},
};

inline constexpr SfxBank sfxBank{sfxEffects, std::size(sfxEffects)};
}  // namespace gemini
