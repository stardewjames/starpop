// Opus's sound effects: warm sine, triangle and bell tones. Every pitched effect is written in
// C major and moved into the key of the music playing (SfxLayers::keyShift), so pickups,
// combos, menu blips and the Maestro's metronome land on notes of the current song.
#pragma once
#include "sfx.hpp"

namespace opus::effects {

using L = SfxLayers;

// Gems climb the major pentatonic one pickup at a time, so a stream of them plays a scale.
inline int gemStep = 0;
inline constexpr int pentatonic[] = {72, 74, 76, 79, 81, 84, 86, 88};

inline constexpr SfxEffect bank[] = {
    {"bigboom", 380, [](L s, double) {
      const int k = s.keyShift();
      s.duck(.34, .72);
      s.sweep(Wave::Sine, 118, 34, .72, .27);
      s.sweep(Wave::Triangle, 210, 46, .40, .12, .010);
      s.dust(3300, .34, .21, 0, -.24);
      s.dust(1250, .70, .17, .06, .30);
      s.chord(Wave::Bell, {72 + k, 76 + k, 79 + k, 84 + k}, .70, .060, .16, .03);
    }},
    {"blink", 110, [](L s, double) {
      s.dust(7200, .05, .09, 0, -.34);
      s.sweep(Wave::Sine, 1180, 2450, .09, .085, 0, -.20);
      s.sweep(Wave::Triangle, 2300, 820, .12, .06, .035, .28);
    }},
    {"bonk", 95, [](L s, double) {
      s.sweep(Wave::Triangle, 226, 88, .13, .22);
      s.dust(880, .035, .12);
      s.sweep(Wave::Sine, 110, 66, .10, .10, .02);
    }},
    {"boom", 68, [](L s, double) {
      s.dust(2500, .07, .14, 0, -.10);
      s.dust(820, .18, .12, .012, .14);
      s.sweep(Wave::Sine, 134, 47, .21, .17);
    }},
    {"chain", 90, [](L s, double combo) {
      const int k = s.keyShift();
      const int pitch = pentatonic[std::clamp(int(combo), 1, 8) - 1] + k;
      s.note(Wave::Triangle, pitch, .08, .078, 0, -.16);
      s.note(Wave::Bell, pitch + 12, .18, .060, .035, .20);
    }},
    {"coin", 92, [](L s, double) {  // sol, then do
      const int k = s.keyShift();
      s.note(Wave::Triangle, 79 + k, .045, .058, 0, -.06);
      s.note(Wave::Bell, 84 + k, .15, .070, .040, .12);
    }},
    {"confirm", 105, [](L s, double) {
      const int k = s.keyShift();
      s.dust(2600, .02, .045);
      s.run(Wave::Triangle, {67 + k, 72 + k, 76 + k}, .032, .07, .085, 0, -.12, .12);
      s.note(Wave::Bell, 79 + k, .16, .055, .096, .10);
    }},
    {"dice", 44, [](L s, double face) {
      s.dust(1500 + 260 * face, .02, .08, 0, -.12);
      s.sweep(Wave::Triangle, 470 + 90 * face, 330 + 30 * face, .036, .07);
      s.dust(1100, .024, .045, .02, .14);
    }},
    {"die", 420, [](L s, double) {
      const int k = s.keyShift();
      s.duck(.40, .72);
      s.dust(3800, .16, .19);
      s.sweep(Wave::Saw, 330, 80, .36, .10);
      s.sweep(Wave::Sine, 150, 38, .66, .23);
      s.run(Wave::Bell, {76 + k, 72 + k, 69 + k, 64 + k}, .085, .26, .070, .10, -.24, .16);
    }},
    {"extend", 290, [](L s, double) {
      const int k = s.keyShift();
      s.run(Wave::Triangle, {67 + k, 72 + k, 76 + k, 79 + k, 84 + k}, .052, .12, .090, 0, -.24, .12);
      s.chord(Wave::Bell, {84 + k, 88 + k, 91 + k}, .45, .075, .27, .02);
      s.note(Wave::Sine, 60 + k, .34, .09, .27);
    }},
    {"freeze", 260, [](L s, double) {
      const int k = s.keyShift();
      s.duck(.20, .36);
      s.dust(8200, .26, .10, 0, -.30);
      s.sweep(Wave::Bell, 2050, 560, .42, .11, 0, .26);
      s.sweep(Wave::Sine, 380, 72, .55, .15, .02);
      s.chord(Wave::Sine, {84 + k, 88 + k, 91 + k}, .40, .035, .12, .025);
    }},
    {"gate", 175, [](L s, double) {
      const int k = s.keyShift();
      s.dust(1800, .05, .085);
      s.sweep(Wave::Triangle, 186, 118, .17, .13);
      s.note(Wave::Bell, 79 + k, .22, .095, .045, -.30);
      s.note(Wave::Bell, 72 + k, .28, .090, .11, .30);
    }},
    {"gem", 49, [](L s, double) {
      const int pitch = pentatonic[gemStep] + s.keyShift();
      gemStep = (gemStep + 1) % int(std::size(pentatonic));
      s.note(Wave::Sine, pitch + 12, .045, .040);
      s.note(Wave::Bell, pitch + 24, .06, .018, .006, .10);
    }},
    {"graze", 62, [](L s, double) {
      s.dust(6500, .028, .05);
      s.sweep(Wave::Sine, 1800, 1150, .026, .02, 0, -.14);
    }},
    {"hit", 46, [](L s, double) {
      s.sweep(Wave::Triangle, 420, 190, .045, .094);
      s.dust(2500, .024, .05);
    }},
    {"magnet", 150, [](L s, double) {
      s.sweep(Wave::Sine, 78, 205, .30, .125);
      s.sweep(Wave::Triangle, 156, 410, .20, .055, .04, -.20);
      s.sweep(Wave::Sine, 160, 405, .19, .055, .07, .20);
    }},
    {"nope", 135, [](L s, double) {
      s.sweep(Wave::Pulse, 196, 164, .07, .07);
      s.sweep(Wave::Triangle, 150, 118, .12, .10, .05);
    }},
    {"note", 32, [](L s, double pitch) {
      const double p = pitch + s.keyShift();
      s.note(Wave::Triangle, p, .21, .14);
      s.note(Wave::Bell, p + 12, .11, .05, .008);
    }},
    {"pause", 105, [](L s, double) {  // sol falls to do
      const int k = s.keyShift();
      s.dust(1500, .03, .045);
      s.note(Wave::Triangle, 79 + k, .08, .088);
      s.note(Wave::Sine, 72 + k, .16, .10, .05);
    }},
    {"phase", 300, [](L s, double phase) {
      const int k = s.keyShift();
      s.duck(.22, .32);
      s.dust(3400 + phase * 450, .12, .12);
      s.sweep(Wave::Sine, 82 + phase * 12, 150 + phase * 20, .24, .17);
      if (phase <= 1) s.chord(Wave::Bell, {72 + k, 79 + k}, .30, .085, .04, .05);
      else if (phase == 2) s.chord(Wave::Bell, {72 + k, 76 + k, 79 + k}, .32, .080, .04, .045);
      else {
        s.chord(Wave::Bell, {72 + k, 76 + k, 79 + k, 84 + k}, .36, .075, .04, .04);
        s.sweep(Wave::Triangle, 640, 1300, .26, .10, .05, -.20);
      }
    }},
    {"pop", 73, [](L s, double) {
      s.sweep(Wave::Triangle, 310, 820, .055, .096);
      s.dust(4500, .038, .075);
      s.sweep(Wave::Sine, 760, 960, .07, .04, .016, .12);
    }},
    {"power", 190, [](L s, double) {
      const int k = s.keyShift();
      s.run(Wave::Triangle, {72 + k, 76 + k, 79 + k, 84 + k}, .042, .10, .092, 0, -.15, .10);
      s.note(Wave::Bell, 88 + k, .24, .085, .17, .18);
    }},
    {"reflect", 69, [](L s, double) {
      s.sweep(Wave::Triangle, 880, 1620, .044, .10, 0, -.14);
      s.sweep(Wave::Bell, 1520, 2420, .075, .06, .016, .26);
    }},
    {"respawn", 250, [](L s, double) {
      const int k = s.keyShift();
      s.dust(2100, .12, .07);
      s.sweep(Wave::Sine, 116, 232, .24, .125);
      s.run(Wave::Triangle, {67 + k, 72 + k, 76 + k}, .05, .12, .088, .04, -.16, .16);
      s.note(Wave::Bell, 79 + k, .26, .092, .19, .10);
    }},
    {"resume", 105, [](L s, double) {  // do rises to sol
      const int k = s.keyShift();
      s.dust(3000, .022, .042);
      s.note(Wave::Triangle, 72 + k, .07, .086);
      s.note(Wave::Sine, 79 + k, .16, .10, .045);
    }},
    {"select", 40, [](L s, double) {
      s.dust(3100, .017, .042);
      s.note(Wave::Triangle, 79 + s.keyShift(), .038, .072);
    }},
    {"shatter", 160, [](L s, double) {
      s.dust(7600, .17, .15, 0, -.26);
      s.sweep(Wave::Bell, 1980, 760, .24, .12, .01, -.20);
      s.sweep(Wave::Bell, 2810, 1300, .19, .095, .026, .34);
      s.dust(5100, .26, .09, .035, .26);
    }},
    {"shield", 240, [](L s, double) {
      const int k = s.keyShift();
      s.sweep(Wave::Triangle, 240, 900, .32, .12);
      s.sweep(Wave::Sine, 480, 1800, .28, .085, .016, -.32);
      s.sweep(Wave::Sine, 474, 1815, .27, .08, .03, .32);
      s.note(Wave::Bell, 84 + k, .30, .095, .19);
    }},
    {"shot", 61, [](L s, double pilot) {
      if (pilot == 1) {
        s.sweep(Wave::Sine, 720, 960, .05, .042, 0, -.10);
        s.sweep(Wave::Bell, 1180, 1060, .05, .022, .008, .12);
      } else if (pilot == 2) {
        s.sweep(Wave::Pulse, 820, 480, .028, .032);
        s.sweep(Wave::Triangle, 1150, 760, .036, .032, .005);
      } else {
        s.sweep(Wave::Triangle, 560, 330, .046, .048);
        s.dust(2400, .03, .04, 0, -.14);
      }
    }},
    {"start", 200, [](L s, double) {
      const int k = s.keyShift();
      s.note(Wave::Sine, 60 + k, .32, .11);
      s.run(Wave::Triangle, {67 + k, 72 + k, 74 + k, 76 + k}, .06, .15, .095, .02, -.18, .12);
      s.chord(Wave::Bell, {79 + k, 84 + k}, .34, .085, .27, .03);
    }},
    {"tick", 35, [](L s, double accent) {  // the Maestro's metronome, tuned to his key
      const int k = s.keyShift();
      s.dust(accent ? 5200 : 3000, .022, accent ? .12 : .08);
      s.note(Wave::Triangle, (accent ? 84 : 79) + k, .03, accent ? .080 : .055);
    }},
    {"tink", 70, [](L s, double) {
      s.sweep(Wave::Bell, 1500, 1420, .09, .10);
      s.dust(4400, .022, .062);
    }},
    {"unfreeze", 190, [](L s, double) {
      const int k = s.keyShift();
      s.dust(5400, .11, .08, .025, .26);
      s.sweep(Wave::Triangle, 220, 700, .26, .11);
      s.note(Wave::Bell, 76 + k, .26, .088, .10, -.22);
    }},
    {"warn", 850, [](L s, double) {  // the relative minor's root and fifth, three times
      const int k = s.keyShift();
      s.duck(.26, .50);
      for (int i = 0; i < 3; ++i) {
        const double t = i * .33;
        s.note(Wave::Pulse, 69 + k, .13, .10, t, -.14);
        s.note(Wave::Triangle, 76 + k, .15, .115, t + .10, .14);
      }
      s.sweep(Wave::Sine, 118, 58, .28, .12, .68);
    }},
};

inline constexpr bool sortedByName() {
  for (std::size_t i = 1; i < std::size(bank); ++i)
    if (!(bank[i - 1].name < bank[i].name)) return false;
  return true;
}
static_assert(sortedByName(), "SfxBank lookups need names in ascending order");

inline constexpr SfxBank sfx{bank, std::size(bank)};

}  // namespace opus::effects
