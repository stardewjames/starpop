// Gemini — full interactive soundtrack for STARPOP PANIC!
// 31 multi-section compositions designed around shared harmonic maps for seamless
// bar-locked and tempo-gliding transitions across stages, bosses, and menus.
#pragma once
#include "composer.hpp"
#include "gemini_sfx.hpp"

namespace gemini {
using namespace composer;

// =====================================================================
// SHARED HARMONIC WORLDS
// =====================================================================

// F Major cosmic arcade pop-jazz (Title & Records share syncGroup 10 at 122 BPM)
inline const Progression lobbyProg{
    {41, {57, 60, 64, 67}},  // Fmaj9
    {43, {59, 62, 64, 69}},  // G13
    {40, {55, 59, 62, 67}},  // Em7
    {45, {55, 60, 64, 69}},  // Am7
    {38, {57, 60, 64, 65}},  // Dm9
    {43, {57, 59, 62, 65}},  // G9
    {36, {58, 62, 65, 69}},  // C9sus4 (Bbmaj7/C)
    {36, {58, 64, 67, 69}},  // C13
};

// D Minor -> hopeful F Major cadence (Defeat / Continue)
inline const Progression defeatProg{
    {38, {57, 60, 64, 65}},  // Dm9
    {46, {57, 58, 62, 65}},  // BbMaj7
    {43, {58, 62, 65, 69}},  // Gm9
    {45, {57, 61, 64, 67}},  // A7
    {38, {57, 60, 64, 65}},  // Dm9
    {36, {57, 60, 64, 69}},  // Fmaj7/C
    {43, {58, 62, 65, 67}},  // Gm7
    {36, {58, 60, 65, 67}},  // C9sus4
};

// Stage 1: Eb Major Candy Nebula + Gumball Grande (all 8 cues share syncGroup 1!)
inline const Progression candyProg{
    {39, {58, 62, 63, 67}},  // EbMaj9
    {36, {58, 62, 63, 67}},  // Cm9
    {44, {56, 60, 63, 67}},  // AbMaj7
    {46, {56, 60, 62, 67}},  // Bb13
    {43, {58, 62, 65, 67}},  // Gm7
    {36, {58, 62, 63, 67}},  // Cm9
    {41, {56, 60, 63, 67}},  // Fm9
    {46, {56, 60, 63, 65}},  // Bb9sus4
};

inline const Progression candyClearProg{
    {39, {58, 62, 63, 67}},  // EbMaj9
    {44, {56, 60, 63, 67}},  // AbMaj7
    {46, {56, 60, 62, 67}},  // Bb13
    {39, {58, 62, 63, 67}},  // EbMaj9
    {41, {56, 60, 63, 67}},  // Fm9
    {43, {58, 62, 65, 67}},  // Gm7
    {44, {56, 60, 63, 67}},  // AbMaj7
    {39, {58, 62, 63, 67}},  // EbMaj9
};

// Stage 2 Flight + Warning: G Minor sky jazz concert (all 4 cues share syncGroup 2 at 120 BPM!)
inline const Progression cloudProg{
    {43, {58, 62, 65, 69}},  // Gm9
    {36, {58, 62, 63, 67}},  // Cm9
    {41, {57, 62, 63, 67}},  // F13
    {46, {57, 60, 62, 65}},  // BbMaj9
    {39, {58, 62, 65, 67}},  // EbMaj9
    {45, {57, 60, 63, 67}},  // Am7b5
    {38, {54, 60, 63, 69}},  // D7b9
    {38, {54, 57, 60, 67}},  // D11 -> resolves to Gm9 OR Maestro's G Major!
};

// Stage 2 Boss (Maestro) + Clear: G Major symphonic arcade concert (parallel major resolution!)
inline const Progression maestroProg{
    {43, {59, 62, 66, 67}},  // Gmaj7
    {42, {57, 62, 66, 69}},  // D/F#
    {40, {59, 62, 66, 67}},  // Em9
    {47, {57, 59, 62, 66}},  // Bm7
    {36, {59, 62, 64, 67}},  // Cmaj9
    {47, {55, 59, 62, 67}},  // G/B
    {45, {55, 59, 60, 64}},  // Am9
    {38, {54, 60, 64, 69}},  // D9
};

// Stage 3: F# Minor Crystal Palace + Queen Mirra (all 8 cues share syncGroup 3!)
inline const Progression crystalProg{
    {42, {57, 61, 64, 68}},  // F#m9
    {38, {57, 61, 64, 66}},  // Dmaj9
    {45, {57, 59, 61, 64}},  // Aadd9
    {44, {56, 59, 64, 68}},  // E/G#
    {47, {57, 61, 62, 66}},  // Bm9
    {45, {57, 61, 66, 69}},  // F#m/A
    {44, {56, 59, 62, 66}},  // G#m7b5
    {37, {56, 59, 61, 65}},  // C#7
};

// Stage 3 Clear: A Major sunrise resolution (relative major of F# Minor!)
inline const Progression crystalClearProg{
    {45, {57, 61, 64, 68}},  // Amaj7
    {40, {56, 59, 64, 68}},  // E
    {42, {57, 61, 64, 68}},  // F#m9
    {38, {57, 61, 64, 66}},  // Dmaj9
    {47, {57, 61, 62, 66}},  // Bm9
    {40, {56, 59, 62, 64}},  // E7
    {38, {57, 61, 64, 66}},  // Dmaj9
    {45, {57, 61, 64, 68}},  // Amaj7
};

// =====================================================================
// CURATED STYLES (Grooves, Instrumentations & Section Dynamics)
// =====================================================================

inline Style makeTitleStyle() {
  Style s;
  s.kick = 0x0901; s.kickAlt = 0x4101;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x1000;
  s.hat = 0x5555; s.openHat = 0x4000;
  s.bassMask = 0x4545; s.bassAlt = 0x5145;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.64f;
  s.compMask = 0x4241; s.compAlt = 0x4441;
  s.compPatch = Patch::Piano; s.compGain = 0.24f; s.compLen = 2.8f; s.compStrum = 0.04f;
  s.padPatch = Patch::Strings; s.padGain = 0.14f; s.padBSectionLift = true;
  s.arpMask = 0x2222; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Sparkle; s.arpGain = 0.21f;
  s.drumGain = 0.56f; s.swing = 0.10f;
  return s;
}

inline Style makeLoungeStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x0401;
  s.snare = 0x0000; s.snareAlt = 0x0000;
  s.rim = 0x1010;
  s.ride = 0x4545;
  s.bassMask = 0x1111; s.bassAlt = 0x1111;
  s.bassPatch = Patch::Bass; s.bassMode = BassMode::Walking; s.bassGain = 0.56f;
  s.compMask = 0x0401; s.compAlt = 0x4011;
  s.compPatch = Patch::Piano; s.compGain = 0.25f; s.compLen = 4.2f; s.compStrum = 0.05f;
  s.padPatch = Patch::Strings; s.padGain = 0.12f;
  s.arpMask = 0x0802; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Up; s.arpGain = 0.14f;
  s.drumGain = 0.38f; s.swing = 0.22f; s.crashOnSection = false; s.tomFills = false;
  return s;
}

inline Style makeVictoryStyle() {
  Style s;
  s.kick = 0x1111; s.kickAlt = 0x5111;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x1010;
  s.hat = 0x5555; s.openHat = 0x4040;
  s.bassMask = 0x4545; s.bassAlt = 0x5545;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.68f;
  s.compMask = 0x4444; s.compAlt = 0x4445;
  s.compPatch = Patch::Brass; s.compGain = 0.22f; s.compLen = 2.4f; s.compStrum = 0.02f;
  s.padPatch = Patch::Strings; s.padGain = 0.16f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::UpDown; s.arpGain = 0.22f;
  s.drumGain = 0.64f; s.swing = 0.06f;
  return s;
}

inline Style makeBalladStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x0401;
  s.rim = 0x1000;
  s.hat = 0x4444;
  s.bassMask = 0x0101; s.bassAlt = 0x0101;
  s.bassPatch = Patch::Bass; s.bassMode = BassMode::Pedal; s.bassGain = 0.54f;
  s.compMask = 0x0101; s.compAlt = 0x0101;
  s.compPatch = Patch::Piano; s.compGain = 0.26f; s.compLen = 6.8f; s.compStrum = 0.06f;
  s.padPatch = Patch::Strings; s.padGain = 0.18f;
  s.arpMask = 0x1010; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Up; s.arpGain = 0.16f;
  s.drumGain = 0.34f; s.swing = 0.06f; s.crashOnSection = false; s.tomFills = false;
  return s;
}

// --- Stage 1 Styles ---
inline Style makeCandyPopStyle() {
  Style s;
  s.kick = 0x0901; s.kickAlt = 0x4901;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x1010;
  s.hat = 0x5555; s.openHat = 0x4000;
  s.bassMask = 0x4545; s.bassAlt = 0x5545;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.68f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Piano; s.compGain = 0.23f; s.compLen = 2.0f; s.compStrum = 0.03f;
  s.padPatch = Patch::Strings; s.padGain = 0.11f;
  s.arpMask = 0x2222; s.arpPatch = Patch::Marimba; s.arpMode = ArpMode::UpDown; s.arpGain = 0.23f;
  s.drumGain = 0.64f; s.swing = 0.08f;
  return s;
}

inline Style makeCandyFunkStyle() {
  Style s;
  s.kick = 0x0941; s.kickAlt = 0x4901;
  s.snare = 0x1010; s.snareAlt = 0x1210;
  s.clap = 0x1000;
  s.hat = 0x5555; s.openHat = 0x0040; s.rim = 0x0208;
  s.bassMask = 0xa245; s.bassAlt = 0x4a45;
  s.bassPatch = Patch::SlapBass; s.bassMode = BassMode::Funk; s.bassGain = 0.80f;
  s.compMask = 0x4244; s.compAlt = 0x4844;
  s.compPatch = Patch::Organ; s.compGain = 0.27f; s.compLen = 2.1f; s.compStrum = 0.02f;
  s.padPatch = Patch::Strings; s.padGain = 0.09f;
  s.arpMask = 0x1004; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Sparkle; s.arpGain = 0.22f;
  s.drumGain = 0.72f; s.swing = 0.20f;
  return s;
}

inline Style makeCandyDiscoStyle() {
  Style s;
  s.kick = 0x1111; s.kickAlt = 0x5111;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x1010;
  s.hat = 0x5555; s.openHat = 0x4444;
  s.bassMask = 0x5555; s.bassAlt = 0x55d5;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.72f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Piano; s.compGain = 0.22f; s.compLen = 1.8f;
  s.padPatch = Patch::Strings; s.padGain = 0.14f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::UpDown; s.arpGain = 0.21f;
  s.drumGain = 0.72f; s.swing = 0.04f;
  return s;
}

inline Style makeWarningStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x0901;
  s.snare = 0x0000; s.snareAlt = 0x0000;
  s.rim = 0x1010;
  s.bassMask = 0x0101; s.bassAlt = 0x0901;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Pedal; s.bassGain = 0.72f;
  s.padPatch = Patch::Strings; s.padGain = 0.22f; s.padBSectionLift = false;
  s.arpMask = 0x4444; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Down; s.arpGain = 0.17f;
  s.drumGain = 0.62f; s.crashOnSection = false; s.warningMode = true;
  return s;
}

inline Style makeBossMarchStyle() {
  Style s;
  s.kick = 0x0901; s.kickAlt = 0x1901;
  s.snare = 0x1110; s.snareAlt = 0x5110;
  s.hat = 0x5555;
  s.bassMask = 0x4545; s.bassAlt = 0x5545;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.74f;
  s.compMask = 0x0401; s.compAlt = 0x4401;
  s.compPatch = Patch::Brass; s.compGain = 0.23f; s.compLen = 2.4f;
  s.arpMask = 0x2222; s.arpPatch = Patch::Marimba; s.arpMode = ArpMode::Up; s.arpGain = 0.22f;
  s.drumGain = 0.72f;
  return s;
}

inline Style makeBossSpiralStyle() {
  Style s;
  s.kick = 0x0149; s.kickAlt = 0x4249;
  s.snare = 0x1210; s.snareAlt = 0x1210;
  s.hat = 0x5555; s.openHat = 0x4000;
  s.bassMask = 0x5555; s.bassAlt = 0x57a5;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Driving; s.bassGain = 0.74f;
  s.padPatch = Patch::Strings; s.padGain = 0.14f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::UpDown; s.arpGain = 0.26f;
  s.drumGain = 0.76f; s.swing = 0.06f;
  return s;
}

inline Style makeBossCrunchStyle() {
  Style s;
  s.kick = 0x1129; s.kickAlt = 0x4341;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x1010; s.hat = 0x5555; s.openHat = 0x4040;
  s.bassMask = 0x53c5; s.bassAlt = 0x57a5;
  s.bassPatch = Patch::SlapBass; s.bassMode = BassMode::Funk; s.bassGain = 0.84f;
  s.compMask = 0x1041; s.compAlt = 0x4041;
  s.compPatch = Patch::Brass; s.compGain = 0.27f; s.compLen = 2.5f;
  s.padPatch = Patch::Strings; s.padGain = 0.11f;
  s.arpMask = 0x4444; s.arpPatch = Patch::Pulse; s.arpMode = ArpMode::Sparkle; s.arpGain = 0.21f;
  s.drumGain = 0.82f;
  return s;
}

inline Style makeBossSprintStyle() {
  Style s;
  s.kick = 0x1111; s.kickAlt = 0x5111;
  s.snare = 0x1010; s.snareAlt = 0x1410;
  s.clap = 0x1010; s.hat = 0xdddd; s.openHat = 0x4040;
  s.bassMask = 0x5555; s.bassAlt = 0x55d5;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Driving; s.bassGain = 0.78f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Brass; s.compGain = 0.22f; s.compLen = 1.6f;
  s.padPatch = Patch::Strings; s.padGain = 0.15f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Sparkle; s.arpGain = 0.24f;
  s.drumGain = 0.82f;
  return s;
}

// --- Stage 2 Styles (Cloud Concert & Maestro) ---
inline Style makeCloudSwingStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x4101;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.ride = 0x4545; s.rim = 0x0400;
  s.bassMask = 0x1111; s.bassAlt = 0x1111;
  s.bassPatch = Patch::Bass; s.bassMode = BassMode::Walking; s.bassGain = 0.66f;
  s.compMask = 0x4104; s.compAlt = 0x0441;
  s.compPatch = Patch::Piano; s.compGain = 0.25f; s.compLen = 2.6f; s.compStrum = 0.04f;
  s.padPatch = Patch::Strings; s.padGain = 0.12f;
  s.drumGain = 0.56f; s.swing = 0.42f;
  return s;
}

inline Style makeCloudBigBandStyle() {
  Style s;
  s.kick = 0x0941; s.kickAlt = 0x4901;
  s.snare = 0x1010; s.snareAlt = 0x1210;
  s.ride = 0x5555; s.hat = 0x4444;
  s.bassMask = 0xa245; s.bassAlt = 0x4a45;
  s.bassPatch = Patch::SlapBass; s.bassMode = BassMode::Funk; s.bassGain = 0.80f;
  s.compMask = 0x4244; s.compAlt = 0x4442;
  s.compPatch = Patch::Organ; s.compGain = 0.28f; s.compLen = 2.6f;
  s.padPatch = Patch::Strings; s.padGain = 0.10f;
  s.drumGain = 0.72f; s.swing = 0.24f;
  return s;
}

inline Style makeCloudFugueStyle() {
  Style s;
  s.kick = 0x0149; s.kickAlt = 0x4249;
  s.snare = 0x1210; s.snareAlt = 0x1210;
  s.ride = 0x5555; s.hat = 0x4545;
  s.bassMask = 0x5555; s.bassAlt = 0x5545;
  s.bassPatch = Patch::Bass; s.bassMode = BassMode::Walking; s.bassGain = 0.64f;
  s.compMask = 0x4141; s.compAlt = 0x4141;
  s.compPatch = Patch::Piano; s.compGain = 0.19f; s.compLen = 2.0f;
  s.arpMask = 0x2aa0; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::UpDown; s.arpGain = 0.18f;
  s.drumGain = 0.66f; s.swing = 0.16f;
  return s;
}

inline Style makeMaestroOvertureStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x1101;
  s.snare = 0x1010; s.snareAlt = 0x1110;
  s.ride = 0x1111; s.hat = 0x4444;
  s.bassMask = 0x1111; s.bassAlt = 0x5111;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Stride; s.bassGain = 0.68f;
  s.compMask = 0x1111; s.compAlt = 0x1111;
  s.compPatch = Patch::Piano; s.compGain = 0.22f; s.compLen = 2.8f;
  s.padPatch = Patch::Strings; s.padGain = 0.18f;
  s.drumGain = 0.64f;
  return s;
}

inline Style makeMaestroRagtimeStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x0101;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.rim = 0x4444; s.hat = 0x5555;
  s.bassMask = 0x1111; s.bassAlt = 0x1111;
  s.bassPatch = Patch::Bass; s.bassMode = BassMode::Stride; s.bassGain = 0.68f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Piano; s.compGain = 0.26f; s.compLen = 1.6f; s.compStrum = 0.02f;
  s.drumGain = 0.60f; s.swing = 0.14f;
  return s;
}

inline Style makeMaestroSyncoStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x0401;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x4444;  // Locks right to the pink offbeat bullets on step 2, 6, 10, 14!
  s.hat = 0x5555;
  s.bassMask = 0x4545; s.bassAlt = 0x4545;
  s.bassPatch = Patch::SlapBass; s.bassMode = BassMode::Octave; s.bassGain = 0.76f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Organ; s.compGain = 0.26f; s.compLen = 1.8f;
  s.padPatch = Patch::Strings; s.padGain = 0.10f;
  s.arpMask = 0x4444; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Offbeat; s.arpGain = 0.28f;
  s.drumGain = 0.74f;
  return s;
}

inline Style makeMaestroPrestoStyle() {
  Style s;
  s.kick = 0x1111; s.kickAlt = 0x5111;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.hat = 0x5555; s.ride = 0x1111;
  s.bassMask = 0x5555; s.bassAlt = 0x5555;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Driving; s.bassGain = 0.74f;
  s.compMask = 0x1111; s.compAlt = 0x1111;
  s.compPatch = Patch::Brass; s.compGain = 0.23f; s.compLen = 2.0f;
  s.padPatch = Patch::Strings; s.padGain = 0.18f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Up; s.arpGain = 0.22f;
  s.drumGain = 0.78f;
  return s;
}

// --- Stage 3 Styles (Crystal Palace & Queen Mirra) ---
inline Style makeCrystalGlassStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x8101;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.hat = 0x5555; s.openHat = 0x4000;
  s.bassMask = 0x4445; s.bassAlt = 0x5445;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.70f;
  s.padPatch = Patch::Strings; s.padGain = 0.17f;
  s.arpMask = 0x5555; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::UpDown; s.arpGain = 0.25f;
  s.drumGain = 0.64f;
  return s;
}

inline Style makeCrystalDriveStyle() {
  Style s;
  s.kick = 0x1111; s.kickAlt = 0x1191;
  s.snare = 0x1010; s.snareAlt = 0x1010;
  s.clap = 0x1010; s.hat = 0x5555; s.openHat = 0x4040;
  s.bassMask = 0x5555; s.bassAlt = 0x55d5;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Driving; s.bassGain = 0.76f;
  s.compMask = 0x0101; s.compAlt = 0x0101;
  s.compPatch = Patch::Piano; s.compGain = 0.22f; s.compLen = 5.0f;
  s.padPatch = Patch::Strings; s.padGain = 0.16f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Sparkle; s.arpGain = 0.23f;
  s.drumGain = 0.76f;
  return s;
}

inline Style makeMirraBaroqueStyle() {
  Style s;
  s.kick = 0x0101; s.kickAlt = 0x1101;
  s.snare = 0x1110; s.snareAlt = 0x1110;
  s.hat = 0x5555;
  s.bassMask = 0x4545; s.bassAlt = 0x5545;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Octave; s.bassGain = 0.74f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Pluck; s.compGain = 0.24f; s.compLen = 1.6f; s.compStrum = 0.02f;
  s.padPatch = Patch::Strings; s.padGain = 0.18f;
  s.arpMask = 0x2222; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::Down; s.arpGain = 0.23f;
  s.drumGain = 0.72f;
  return s;
}

inline Style makeMirraCloneStyle() {
  Style s;
  s.kick = 0x0149; s.kickAlt = 0x4249;
  s.snare = 0x1210; s.snareAlt = 0x1210;
  s.clap = 0x1000; s.hat = 0x5555; s.openHat = 0x4000;
  s.bassMask = 0x6945; s.bassAlt = 0x5b45;
  s.bassPatch = Patch::SlapBass; s.bassMode = BassMode::Driving; s.bassGain = 0.80f;
  s.padPatch = Patch::Strings; s.padGain = 0.19f;
  s.arpMask = 0x4444; s.arpPatch = Patch::Bell; s.arpMode = ArpMode::Sparkle; s.arpGain = 0.23f;
  s.drumGain = 0.80f; s.swing = 0.08f;
  return s;
}

inline Style makeMirraPrismStyle() {
  Style s;
  s.kick = 0x1111; s.kickAlt = 0x5111;
  s.snare = 0x1010; s.snareAlt = 0x1410;
  s.clap = 0x1010; s.hat = 0xdddd; s.openHat = 0x4444;
  s.bassMask = 0x5555; s.bassAlt = 0x55d5;
  s.bassPatch = Patch::SubBass; s.bassMode = BassMode::Driving; s.bassGain = 0.80f;
  s.compMask = 0x4444; s.compAlt = 0x4444;
  s.compPatch = Patch::Brass; s.compGain = 0.24f; s.compLen = 2.0f;
  s.padPatch = Patch::Strings; s.padGain = 0.20f;
  s.arpMask = 0xaaaa; s.arpPatch = Patch::Chime; s.arpMode = ArpMode::UpDown; s.arpGain = 0.26f;
  s.drumGain = 0.84f;
  return s;
}

// =====================================================================
// STAGE 1 — CANDY NEBULA & GUMBALL GRANDE (Eb Major, syncGroup 1)
// =====================================================================
inline StageScore candyNebula() {
  constexpr int sync = 1;
  constexpr int root = 3;  // Eb
  return {
    // 3 Flight Chapters (all 138 BPM, 16 bars, seamless barline swaps!)
    {{
      buildCue("Cotton Candy Launchpad", 138, sync, root, false, candyProg, makeCandyPopStyle(),
        {Patch::Lead, 0.72f, -0.06f, 72, {
          // A section: bright bubbly arcade hook
          "G . Bb G Eb ~ . F",   "G . Bb +C G ~ . .",   "Ab . +C Bb Ab . G F",  "G ~ . F D ~ . -Bb",
          "G . Bb G F ~ . G",    "Eb ~ . G Bb . +C .",  "Ab . G F Eb . F G",    "F ~ ~ . . . . .",
          // B section: soaring starpop chorus lift!
          "+Eb! . +D +C Bb ~ G .", "+Eb! . +D +C G ~ . .", "+C! . Bb Ab G . Ab +C", "+D ~ . +C Bb ~ . .",
          "+Eb . +D Bb G ~ Bb .", "+C . Bb G Eb ~ . G",   "Ab . +C Bb Ab . G F",   "Bb! ~ +D ~ +Eb ~ . .",
        }},
        {Patch::Flute, 0.44f, 0.26f, 72, {
          ". . . . . Bb G F",    ". . . . . Eb G Bb",   ". . . . . +C Bb Ab",   ". . . . . F Bb D",
          ". . . . . Bb G D",    ". . . . . G +C +D",   ". . . . . +C Bb Ab",   ". . D F Ab Bb . .",
          "Bb ~ . G Eb ~ . .",   "G ~ . Bb +C ~ . .",   "Ab ~ . F Eb ~ . .",    "F ~ . Ab Bb ~ . .",
          "Bb ~ . G D ~ . .",    "Eb ~ . G +C ~ . .",   "F ~ . Ab +C ~ . .",    "F ~ Bb ~ G ~ . .",
        }}),

      buildCue("Domino Fizz Funk", 138, sync, root, false, candyProg, makeCandyFunkStyle(),
        {Patch::Brass, 0.70f, -0.08f, 72, {
          // Funky syncopated bounce for Domino Mines, Dicey & Taffy Switchback!
          ". G^ . Bb^ . +C Bb G", ". Eb^ . G^ Bb . G .", ". Ab^ . +C^ . +Eb +C Ab", "Bb! ~ . Ab G F D .",
          ". Bb^ . G^ . F D -Bb", ". G^ . Bb^ +C . G .", ". Ab^ . G^ F . Eb F",     "Bb! ~ . G F ~ . .",
          // B section: call-and-response brass & funky runs
          "+Eb^ . . +D^ +C Bb G .", "+C^ . . Bb^ G Eb G .", "+C . +Eb +F +Eb +C Ab .", "+D! ~ +C Bb F ~ . .",
          "Bb . +D +Eb +D Bb G .",  "+C . +Eb +D +C G Eb .", "Ab . +C +Eb +D +C Ab F",  "Bb! ~ . +D^ +Eb! ~ . .",
        }},
        {Patch::Marimba, 0.50f, 0.30f, 60, {
          "Eb . G Bb . . . .",   "C . G Bb . . . .",    "Ab . +C +Eb . . . .",  "Bb . +D +F . . . .",
          "G . Bb +D . . . .",   "C . Eb G . . . .",    "F . Ab +C . . . .",    "Bb . +C +D . . . .",
          "Eb . Bb G . . . .",   "C . Bb G . . . .",    "Ab . +Eb +C . . . .",  "Bb . +F +D . . . .",
          "G . +D Bb . . . .",   "C . G +C . . . .",    "F . +C Ab . . . .",    "Bb . +D +F . . . .",
        }}),

      buildCue("Ribbon Nebula Sprint", 138, sync, root, false, candyProg, makeCandyDiscoStyle(),
        {Patch::Lead, 0.74f, -0.06f, 72, {
          // High-energy disco-arcade drive through the Sugar Braid!
          "Eb G Bb +Eb! ~ +D +C Bb", "+C G Eb G +C! ~ Bb G", "Ab +C +Eb +C +F ~ +Eb +C", "+D Bb F Bb +D! ~ +C Bb",
          "Bb G D G Bb ~ +C +D",     "+Eb +C G Eb +C ~ Bb G", "Ab F +C Ab +Eb ~ +D +C",   "+D! ~ +C Bb F ~ Bb .",
          // B section: octave-lifting climax
          "+Eb! ~ +F +G +F +Eb +D +C", "+Eb! ~ +D +C G ~ +C +D", "+Eb +F +G +Ab +G +F +Eb +C", "+D! ~ +F +D Bb ~ . .",
          "+G! ~ +F +D Bb ~ +D +F",    "+Eb! ~ +D +C G ~ +C +D", "+C +Eb +F +Ab +G +F +Eb +C", "+D! ~ +F +D +Eb! ~ . .",
        }},
        {Patch::Chime, 0.42f, 0.28f, 72, {
          "Bb ~ . G Bb ~ . .",   "G ~ . Eb G ~ . .",    "Ab ~ . +C Ab ~ . .",   "Bb ~ . F Bb ~ . .",
          "G ~ . D G ~ . .",     "Eb ~ . G +C ~ . .",   "F ~ . Ab +C ~ . .",    "F ~ Ab ~ Bb ~ . .",
          "G ~ +C ~ Bb ~ . .",   "G ~ Bb ~ +C ~ . .",   "+C ~ +Eb ~ +C ~ . .",  "Bb ~ +D ~ F ~ . .",
          "D ~ G ~ Bb ~ . .",    "Eb ~ G ~ +C ~ . .",   "Ab ~ +C ~ +Eb ~ . .",  "Bb ~ +D ~ +Eb ~ . .",
        }}),
    }},

    // Warning (8 bars, 138 BPM, locked to syncGroup 1!)
    buildCue("Sugarquake Incoming", 138, sync, root, false, candyProg, makeWarningStyle(),
      {Patch::Brass, 0.68f, -0.05f, 60, {
        "Eb! ~ ~ . G . Bb .",  "C! ~ ~ . G . Eb .",   "Ab! ~ ~ . +C . Eb .", "Bb! ~ ~ . +D . F .",
        "G! ~ ~ . Bb . +D .",  "C! ~ ~ . Eb . G .",   "F! ~ ~ . Ab . +C .",  "Bb! ~ F ~ Ab ~ Bb .",
      }},
      {Patch::Chime, 0.42f, 0.28f, 72, {
        ". . Bb . . G . .",    ". . G . . Eb . .",    ". . +C . . Ab . .",   ". . +D . . Bb . .",
        ". . +D . . Bb . .",   ". . +C . . G . .",    ". . +C . . Ab . .",   ". . +D . +F . +D .",
      }}, {}, 8),

    // Stage 1 Clear (8 bars, 124 BPM, Eb Major)
    buildCue("Confetti Cascade", 124, 0, root, false, candyClearProg, makeVictoryStyle(),
      {Patch::Lead, 0.72f, -0.05f, 72, {
        "Eb G Bb +Eb! ~ +D +C Bb", "+C Ab +C +Eb ~ +C Ab .", "+D Bb F Bb +D ~ +F +D", "+Eb! ~ Bb G Eb ~ . .",
        "Ab +C +Eb +F ~ +Eb +C .", "Bb +D +F +G ~ +F +D .",  "+Ab +G +F +Eb +C ~ Ab .", "Bb +D +Eb! ~ ~ ~ . .",
      }},
      {Patch::Flute, 0.46f, 0.25f, 72, {
        "G ~ Bb ~ G ~ . .",    "Eb ~ Ab ~ +C ~ . .",  "F ~ Bb ~ +D ~ . .",   "G ~ Bb ~ +Eb ~ . .",
        "F ~ Ab ~ +C ~ . .",   "G ~ Bb ~ +D ~ . .",   "Ab ~ +C ~ +Eb ~ . .", "G ~ Bb ~ +Eb ~ . .",
      }}, {}, 8),

    // 4 Gumball Grande Boss Waves (ALL share syncGroup 1 + smooth tempo escalation 142 -> 146 -> 150 -> 156!)
    {{
      buildCue("Gumball Grande: Sweet Serve", 142, sync, root, false, candyProg, makeBossMarchStyle(),
        {Patch::Lead, 0.74f, -0.05f, 72, {
          // Wave 1: bouncy carnival volley rhythm
          "Eb! . -Bb Eb G . Bb .", "+C! . G Eb G . +C .",  "Ab! . Eb Ab +C . +Eb .", "+D! . Bb F Bb . +D .",
          "Bb! . G D G . Bb .",    "+C! . G Eb C . G .",   "Ab! . F C F . Ab .",     "Bb! ~ F Ab Bb ~ D .",
          "+Eb! . Bb G +Eb . +D +C", "+C! . G Eb +C . Bb G", "+F! . +Eb +C Ab . +C +Eb", "+D! . +C Bb F . Bb +D",
          "+G! . +F +D Bb . G Bb", "+Eb! . +D +C G . Eb G",  "+C! . +Eb +F +Eb . +C Ab", "Bb! . +D +F +Eb! ~ . .",
        }},
        {Patch::Brass, 0.46f, 0.24f, 60, {
          "Eb^ . . . G^ . . .",  "C^ . . . G^ . . .",   "Ab^ . . . +C^ . . .", "Bb^ . . . +D^ . . .",
          "G^ . . . Bb^ . . .",  "C^ . . . Eb^ . . .",  "F^ . . . Ab^ . . .",  "Bb^ . F^ . Ab^ . . .",
          "Eb^ . . . Bb^ . . .", "C^ . . . +C^ . . .",  "Ab^ . . . +Eb^ . . .","Bb^ . . . +F^ . . .",
          "G^ . . . +D^ . . .",  "C^ . . . +C^ . . .",  "F^ . . . +C^ . . .",  "Bb^ . +D^ . +Eb^ . . .",
        }}, {}, 16, true),

      buildCue("Gumball Grande: Swirl Overdrive", 146, sync, root, false, candyProg, makeBossSpiralStyle(),
        {Patch::Lead, 0.74f, -0.06f, 72, {
          // Wave 2: dizzying swirling spiral lines
          "G Bb +Eb +D +C Bb G F",  "G Bb +C +D +Eb +D +C G",  "Ab +C +Eb +F +Eb +C Ab G", "Bb +D +F +G +F +D Bb Ab",
          "G Bb +D +F +D Bb G F",   "Eb G +C +D +Eb +C G Eb",  "F Ab +C +Eb +D +C Ab F",   "Bb +C +D +F +Eb +D Bb .",
          "+Eb +G +F +Eb +D +C Bb G", "+C +Eb +D +C Bb G Eb G", "+Ab +G +F +Eb +C Ab +C +Eb", "+F +Eb +D +C Bb F Bb +D",
          "+G +F +D Bb G Bb +D +F",   "+Eb +D +C G Eb G +C +D", "+F +Eb +C Ab F Ab +C +Eb",   "+D +F +D Bb +Eb! ~ . .",
        }},
        {Patch::Flute, 0.44f, 0.28f, 72, {
          "Eb ~ . G Bb ~ . .",    "C ~ . G +C ~ . .",    "Ab ~ . +C +Eb ~ . .", "Bb ~ . +D +F ~ . .",
          "G ~ . Bb +D ~ . .",    "G ~ . +C +Eb ~ . .",  "Ab ~ . +C +F ~ . .",  "Bb ~ . +D +F ~ . .",
          "Bb ~ +Eb ~ +D ~ . .",  "G ~ +C ~ Bb ~ . .",   "+C ~ +F ~ +Eb ~ . .", "+D ~ +F ~ Bb ~ . .",
          "+D ~ +G ~ +F ~ . .",   "+C ~ +Eb ~ +D ~ . .", "+C ~ +F ~ +Eb ~ . .", "+D ~ Bb ~ +Eb ~ . .",
        }}, {}, 16, true),

      buildCue("Gumball Grande: Heavy Crunch", 150, sync, root, false, candyProg, makeBossCrunchStyle(),
        {Patch::Brass, 0.74f, -0.05f, 72, {
          // Wave 3: heavy punchy jawbreaker crunch!
          "Eb! . Eb^ G Bb! . G .",  "C! . C^ Eb G! . +C .",   "Ab! . Ab^ +C +Eb! . +C .", "Bb! . Bb^ +D +F! . +D .",
          "G! . G^ Bb +D! . Bb .",  "C! . Eb^ G +C! . G .",   "F! . Ab^ +C +Eb! . +C .",  "Bb! . Ab G F! ~ D .",
          "+Eb! . +Eb^ +D +C! . Bb G", "+C! . +C^ Bb G! . +C +D", "+Eb! . +Eb^ +F +Eb! . +C Ab", "+D! . +F^ +D Bb! . F Bb",
          "+G! . +F^ +D Bb! . +D +F",  "+Eb! . +D^ +C G! . +C +D", "+C! . +Eb^ +F +Ab! . +F +Eb", "+D! ~ +F! ~ +Eb! ~ . .",
        }},
        {Patch::Pulse, 0.46f, 0.26f, 72, {
          ". Bb . G . Eb . G",    ". G . Eb . G . +C",    ". +C . Ab . +Eb . +C", ". +D . Bb . +F . +D",
          ". +D . Bb . G . Bb",   ". +C . G . Eb . G",    ". +C . Ab . F . Ab",   ". +D . Bb . Ab . F",
          ". +G . +Eb . Bb . G",  ". +Eb . +C . G . +C",  ". +Ab . +F . +C . Ab", ". +F . +D . Bb . +D",
          ". +G . +D . Bb . +D",  ". +Eb . +C . G . +C",  ". +F . +C . Ab . +C",  ". +F . +D . +Eb . .",
        }}, {}, 16, true),

      buildCue("Gumball Grande: Tilt Frenzy", 156, sync, root, false, candyProg, makeBossSprintStyle(),
        {Patch::Lead, 0.76f, -0.05f, 72, {
          // Wave 4: blistering arcade pinball finale!
          "Eb G Bb +D +Eb +G +F +Eb", "C Eb G Bb +C +Eb +D +C",  "Ab +C +Eb +G +Ab +G +F +Eb", "Bb +D +F +G +F +D +C Bb",
          "G Bb +D +F +G +F +D Bb",   "C G +C +D +Eb +D +C G",   "F Ab +C +Eb +F +Eb +C Ab",   "Bb +D +F +Ab +G +F +D Bb",
          "+Eb! +D +Eb +G +F +Eb +D +C", "+Eb! +D +C Bb G Bb +C +D", "+Eb +F +G +Ab +G +F +Eb +C", "+D! +C +D +F +G +F +D Bb",
          "+G! +F +G +Bb +G +F +D Bb",   "+Eb! +D +Eb +G +F +Eb +D +C", "+F! +Eb +C +Eb +Ab +G +F +Eb", "+D! +F +Bb +D +Eb! ~ . .",
        }},
        {Patch::Brass, 0.48f, 0.24f, 60, {
          "Eb! ~ Bb ~ G ~ Bb .",  "C! ~ G ~ Eb ~ G .",    "Ab! ~ +Eb ~ +C ~ +Eb .", "Bb! ~ +F ~ +D ~ +F .",
          "G! ~ +D ~ Bb ~ +D .",  "C! ~ +C ~ G ~ +C .",   "F! ~ +C ~ Ab ~ +C .",    "Bb! ~ +F ~ +D ~ Bb .",
          "Eb! ~ +Eb ~ +D ~ +C .","C! ~ +C ~ Bb ~ G .",   "Ab! ~ +Eb ~ +F ~ +Eb .", "Bb! ~ +F ~ +D ~ Bb .",
          "G! ~ +D ~ +F ~ +D .",  "C! ~ +C ~ +Eb ~ +C .", "F! ~ +C ~ +Eb ~ +C .",   "Bb! ~ +D ~ +Eb! ~ . .",
        }}, {}, 16, true),
    }}
  };
}

// =====================================================================
// STAGE 2 — CLOUD CONCERT & MAESTRO (G Minor -> G Major)
// =====================================================================
inline StageScore cloudConcert() {
  constexpr int flightSync = 2;
  constexpr int maestroSync = 20;
  constexpr int root = 7;  // G
  return {
    // 3 Flight Chapters (all 120 BPM, G Minor jazz concert, syncGroup 2!)
    {{
      buildCue("Skyline Soundcheck", 120, flightSync, root, true, cloudProg, makeCloudSwingStyle(),
        {Patch::Flute, 0.74f, -0.14f, 72, {
          // Call-and-response sky swing matching Stage 2's NoteCues!
          "G ~ Bb +D +C ~ Bb .", ". . . . G F Eb D",    "C ~ Eb G A ~ G .",     ". . . . F D Bb .",
          "G ~ Bb +D +Eb ~ +D .",". . . . +C Bb A G",   "F# ~ A +C +Eb ~ +C A", "G ~ ~ . . . . .",
          // B section: soaring jazz concert melody
          "+D! ~ +C Bb G ~ Bb +D", "+Eb! ~ +D +C G ~ . .", "+C! ~ Bb A F ~ A +C",  "+D! ~ +C Bb F ~ . .",
          "+Eb! ~ +D +C Bb ~ G Bb","+C! ~ Bb A Eb ~ G A",  "+D! ~ +C A F# ~ A +C", "Bb! ~ A G D ~ . .",
        }},
        {Patch::Brass, 0.48f, 0.28f, 60, {
          ". . . . . G Bb +D",   "Eb ~ G Bb . . . .",   ". . . . . A +C +Eb",   "D ~ F Bb . . . .",
          ". . . . . G Bb +D",   "A ~ +C +Eb . . . .",  ". . . . . F# A +C",    "D ~ G Bb . . . .",
          "G ~ Bb ~ +D ~ . .",   "G ~ +C ~ +Eb ~ . .",  "F ~ A ~ +C ~ . .",     "F ~ Bb ~ +D ~ . .",
          "G ~ Bb ~ +Eb ~ . .",  "A ~ +C ~ +Eb ~ . .",  "F# ~ A ~ +C ~ . .",    "G ~ Bb ~ +D ~ . .",
        }}),

      buildCue("Brass Section Ambush", 120, flightSync, root, true, cloudProg, makeCloudBigBandStyle(),
        {Patch::Brass, 0.74f, -0.06f, 72, {
          // Punchy big-band funk-fusion for Splitters + Rammers!
          ". G^ . Bb^ . +D +C Bb", ". G^ . +C^ +Eb . +C G", ". A^ . +C^ . +Eb +D +C", "Bb! ~ . A F ~ D .",
          ". G^ . Bb^ . +Eb +D Bb",". A^ . +C^ +Eb . +C A", "F#! . A +C +Eb! . +C A", "G! ~ . F# G ~ . .",
          "+D! . +D^ +C Bb . G Bb", "+Eb! . +Eb^ +D +C . G +C", "+F! . +Eb^ +C A . F A", "+D! . +C^ Bb F . Bb +D",
          "+Eb! . +D^ Bb G . Bb +Eb", "+Eb! . +D^ +C A . Eb A", "+D! . +C^ A F# . A +C", "+D! ~ . A G! ~ . .",
        }},
        {Patch::Piano, 0.46f, 0.24f, 60, {
          "G . Bb +D . . . .",   "C . G Bb . . . .",    "F . A +C . . . .",     "Bb . +D +F . . . .",
          "Eb . G Bb . . . .",   "A . +C +Eb . . . .",  "D . F# A . . . .",     "G . Bb +D . . . .",
          "G . +D Bb . . . .",   "C . +Eb +C . . . .",  "F . +Eb +C . . . .",   "Bb . +F +D . . . .",
          "Eb . +D Bb . . . .",  "A . +Eb +C . . . .",  "D . +C A . . . .",     "D . F# A . . . .",
        }}),

      buildCue("Fugue in the Cumulus", 120, flightSync, root, true, cloudProg, makeCloudFugueStyle(),
        {Patch::Piano, 0.72f, -0.14f, 72, {
          // Baroque-jazz counterpoint weaving between voices!
          "G A Bb +D +C Bb A G",  "Eb G +C +D +Eb +D +C Bb", "A F A +C +Eb +D +C A",   "Bb F Bb +D +F +D Bb A",
          "G Bb +Eb +D +C Bb G F","Eb G A +C +Eb +C A G",    "F# A +C +Eb +D +C A F#", "G Bb +D +C Bb A G .",
          "+D +C Bb A G Bb +D +F","+Eb +D +C Bb G +C +Eb +G","+F +Eb +D +C A +C +Eb +F","+D +C Bb A F Bb +D +F",
          "+Eb +D +C Bb G Bb +D +Eb","+Eb +D +C A Eb G A +C", "+D +C A F# D F# A +C",   "Bb A G F# G ~ . .",
        }},
        {Patch::Flute, 0.52f, 0.28f, 72, {
          ". . G A Bb +D +C Bb",  ". . Eb G +C +D +Eb +C",  ". . A F A +C +Eb +C",    ". . Bb F Bb +D +F +D",
          ". . G Bb +Eb +D +C Bb",". . Eb G A +C +Eb +C",   ". . F# A +C +Eb +D +C",  ". . G Bb +D ~ . .",
          "Bb ~ . A G ~ . .",     "+C ~ . Bb G ~ . .",      "A ~ . G F ~ . .",        "Bb ~ . A F ~ . .",
          "Bb ~ . G Eb ~ . .",    "+C ~ . A Eb ~ . .",      "A ~ . F# D ~ . .",       "G ~ Bb ~ +D ~ . .",
        }}),
    }},

    // Warning (8 bars, 120 BPM, G Minor -> D7 preparation for Maestro's G Major!)
    buildCue("Baton Raised", 120, flightSync, root, true, cloudProg, makeWarningStyle(),
      {Patch::Strings, 0.70f, -0.05f, 72, {
        "G ~ ~ . Bb . +D .",   "Eb ~ ~ . +C . G .",   "A ~ ~ . +C . +Eb .",   "Bb ~ ~ . +D . F .",
        "G ~ ~ . Bb . +Eb .",  "A ~ ~ . +C . +Eb .",  "F# ~ ~ . A . +C .",    "+D ~ +C ~ A ~ F# .",
      }},
      {Patch::Brass, 0.48f, 0.22f, 60, {
        "G! ~ . . . . . .",    "C! ~ . . . . . .",    "F! ~ . . . . . .",     "Bb! ~ . . . . . .",
        "Eb! ~ . . . . . .",   "A! ~ . . . . . .",    "D! ~ . . F#! ~ . .",   "A! ~ . . +C! ~ +D! .",
      }}, {}, 8),

    // Stage 2 Clear (8 bars, 112 BPM, G Major)
    buildCue("Standing Ovation", 112, 0, root, false, maestroProg, makeVictoryStyle(),
      {Patch::Flute, 0.72f, -0.08f, 72, {
        "G B +D +G! ~ +F# +E +D", "+F# +D A +D +F# ~ +E +D", "+E B G B +E ~ +D B", "+F# +D B +D +F# ~ . .",
        "+E +C G +C +E ~ +G +E",  "+D B G B +D ~ +E +D",     "+C A E A +C ~ +E +D", "B +D +G! ~ ~ ~ . .",
      }},
      {Patch::Brass, 0.46f, 0.24f, 60, {
        "G ~ B ~ +D ~ . .",    "F# ~ A ~ +D ~ . .",   "E ~ G ~ B ~ . .",     "F# ~ B ~ +D ~ . .",
        "E ~ G ~ +C ~ . .",    "D ~ G ~ B ~ . .",     "E ~ A ~ +C ~ . .",    "D ~ F# ~ G ~ . .",
      }}, {}, 8),

    // 4 Maestro Boss Waves (conducted via Audio.pulse! All in G Major, 16 bars, exact tempos!)
    {{
      buildCue("Maestro: Grand Overture", 120.0, maestroSync, root, false, maestroProg, makeMaestroOvertureStyle(),
        {Patch::Brass, 0.74f, -0.05f, 72, {
          // Wave 1: majestic, rhythmic on-the-beat symphonic overture
          "G! ~ B ~ +D ~ +G .",  "+F#! ~ +E ~ +D ~ A .", "B! ~ +D ~ +E ~ B .",   "+D! ~ B ~ F# ~ . .",
          "+E! ~ +D ~ +C ~ G .", "+D! ~ +C ~ B ~ G .",   "A! ~ B ~ +C ~ +E .",   "+D! ~ +C ~ A ~ . .",
          "+G! ~ +F# +E +D ~ B .", "+F#! ~ +E +D A ~ +D .", "+E! ~ +D +C B ~ G .", "+F#! ~ +E +D B ~ . .",
          "+G! ~ +F# +E +C ~ +E .", "+G! ~ +F# +D B ~ +D .", "+E! ~ +D +C A ~ +C .", "+D! ~ +F#! ~ +G! ~ . .",
        }},
        {Patch::Flute, 0.48f, 0.26f, 72, {
          "B ~ +D ~ B ~ G .",    "A ~ +D ~ A ~ F# .",    "G ~ B ~ G ~ E .",     "F# ~ B ~ +D ~ . .",
          "G ~ +C ~ +E ~ +C .",  "G ~ B ~ +D ~ B .",     "E ~ A ~ +C ~ A .",    "F# ~ A ~ +D ~ . .",
          "B ~ +D ~ +G ~ +D .",  "A ~ +D ~ +F# ~ +D .",  "G ~ B ~ +E ~ B .",    "B ~ +D ~ +F# ~ . .",
          "+C ~ +E ~ +G ~ +E .", "B ~ +D ~ +G ~ +D .",   "A ~ +C ~ +E ~ +C .",  "A ~ +D ~ +G ~ . .",
        }}),

      buildCue("Maestro: Ragtime Keys", 900.0 / 7.0, maestroSync, root, false, maestroProg, makeMaestroRagtimeStyle(),
        {Patch::Piano, 0.78f, -0.06f, 72, {
          // Wave 2: cascading virtuosic player-piano roll!
          "G B +D B G B +D +E",   "+F# +D A F# A +D +F# +D", "+E B G E G B +E +D",  "+D B F# D F# B +D B",
          "+C G E G +C +E +D +C", "B G D G B +D +C B",       "A E C E A +C B A",    "A F# D F# A +C +D +F#",
          "+G +F# +E +D B G B +D","+F# +E +D +C A F# A +D",  "+E +D +C B G E G B",  "+F# +E +D B F# D F# B",
          "+G +E +C G +C +E +G +E","+G +D B G B +D +G +D",   "+E +C A E A +C +E +D","+D A F# D G B +D +G",
        }},
        {Patch::Chime, 0.42f, 0.28f, 72, {
          "G . . B . . +D .",    "A . . +D . . +F# .",   "G . . B . . +E .",    "F# . . B . . +D .",
          "G . . +C . . +E .",   "G . . B . . +D .",     "E . . A . . +C .",    "F# . . A . . +D .",
          "B . . +D . . +G .",   "A . . +D . . +F# .",   "B . . +E . . +G .",   "B . . +D . . +F# .",
          "+C . . +E . . +G .",  "B . . +D . . +G .",    "A . . +C . . +E .",   "A . . +D . . +G .",
        }}),

      buildCue("Maestro: Offbeat Scherzo", 900.0 / 7.0, maestroSync, root, false, maestroProg, makeMaestroSyncoStyle(),
        {Patch::Lead, 0.72f, -0.08f, 72, {
          // Wave 3: wickedly catchy offbeat accents matching the pink notes!
          ". G! . B! . +D! +E +D", ". A! . +D! . +F#! +E +D", ". G! . B! . +E! +D B", ". F#! . B! . +D! B A",
          ". G! . +C! . +E! +D +C",". G! . B! . +D! +C B",    ". E! . A! . +C! B A",  ". F#! . A! . +D! +C A",
          ". +G! . +F#! . +D! B G",". +F#! . +E! . +D! A F#", ". +E! . +D! . B! G E", ". +F#! . +E! . +D! B F#",
          ". +G! . +E! . +C! G +C",". +G! . +D! . B! G B",    ". +E! . +C! . A! E A", ". +D! . +F#! . +G! ~ .",
        }},
        {Patch::Piano, 0.48f, 0.26f, 60, {
          "G^ . B^ . +D^ . B^ .", "F#^ . A^ . +D^ . A^ .", "E^ . G^ . B^ . G^ .",  "B^ . +D^ . +F#^ . +D^ .",
          "C^ . E^ . G^ . E^ .",  "B^ . +D^ . +G^ . +D^ .","A^ . +C^ . +E^ . +C^ .","D^ . F#^ . A^ . +C^ .",
          "G^ . +D^ . B^ . +D^ .","F#^ . +D^ . A^ . +D^ .","E^ . B^ . G^ . B^ .",   "B^ . +F#^ . +D^ . +F#^ .",
          "C^ . +E^ . +C^ . +E^ .","B^ . +G^ . +D^ . +G^ .","A^ . +E^ . +C^ . +E^ .","D^ . A^ . +D^ . +F#^ .",
        }}),

      buildCue("Maestro: Presto Finale", 3600.0 / 26.0, maestroSync, root, false, maestroProg, makeMaestroPrestoStyle(),
        {Patch::Lead, 0.76f, -0.05f, 72, {
          // Wave 4: electrifying presto finale that thrives from 138 BPM all the way to 200 BPM!
          "G! B +D +G +F# +E +D B",  "+F#! A +D +F# +G +F# +E +D", "+E! B G B +E +G +F# +E", "+F#! +D B +D +F# +E +D B",
          "+E! +C G +C +E +G +F# +E","+D! B G B +D +G +F# +D",     "+C! A E A +C +E +D +C",  "+D! A F# A +D +F# +E +D",
          "+G! +F# +G +A +G +F# +E +D", "+F#! +E +F# +G +F# +E +D A", "+E! +D +E +G +F# +E +D B", "+F#! +E +D +E +F# +G +F# +D",
          "+G! +E +C +E +G +A +G +E",   "+G! +D B +D +G +A +G +D",    "+E! +C A +C +E +G +F# +E", "+D! +F# +A +F# +G! ~ . .",
        }},
        {Patch::Brass, 0.50f, 0.24f, 60, {
          "G! ~ B ~ +D ~ B .",    "F#! ~ A ~ +D ~ A .",    "E! ~ G ~ B ~ G .",     "B! ~ +D ~ +F# ~ +D .",
          "C! ~ G ~ +C ~ G .",    "B! ~ G ~ +D ~ G .",     "A! ~ E ~ +C ~ E .",    "D! ~ A ~ +D ~ A .",
          "G! ~ +D ~ +G ~ +D .",  "F#! ~ +D ~ +F# ~ +D .", "E! ~ B ~ +E ~ B .",    "B! ~ +D ~ +F# ~ +D .",
          "C! ~ +E ~ +G ~ +E .",  "B! ~ +D ~ +G ~ +D .",   "A! ~ +C ~ +E ~ +C .",  "D! ~ +D ~ +G! ~ . .",
        }}),
    }}
  };
}

// =====================================================================
// STAGE 3 — CRYSTAL PALACE & QUEEN MIRRA (F# Minor, syncGroup 3)
// =====================================================================
inline StageScore crystalPalace() {
  constexpr int sync = 3;
  constexpr int root = 6;  // F#
  return {
    // 3 Flight Chapters (all 148 BPM, F# Minor, seamless barline swaps!)
    {{
      buildCue("Glass Corridor", 148, sync, root, true, crystalProg, makeCrystalGlassStyle(),
        {Patch::Chime, 0.74f, -0.06f, 72, {
          // Shimmering crystalline opening gliding through the Crystal Gates
          "F# ~ A +C# B ~ A .",  "F# ~ D A G# ~ F# .",  "E ~ A +C# +E ~ +C# .",  "B ~ G# E G# ~ B .",
          "B ~ +D +F# +E ~ +D .","A ~ +C# +F# +E ~ +C# .","B ~ +D +F# +E ~ +D B", "+C# ~ G# E# G# ~ +C# .",
          // B section: soaring starlight over glass
          "+F#! ~ +E +C# A ~ +C# +E", "+F#! ~ +E +D A ~ . .", "+E! ~ +C# A E ~ A +C#", "+E! ~ +D B G# ~ . .",
          "+F#! ~ +E +D B ~ +D +F#",  "+A! ~ +G# +F# +C# ~ . .", "+F#! ~ +E +D B ~ +D B", "+C#! ~ +E# +G# +F#! ~ . .",
        }},
        {Patch::Flute, 0.46f, 0.26f, 72, {
          "A ~ . F# E ~ . .",    "F# ~ . D A ~ . .",    "A ~ . E +C# ~ . .",   "G# ~ . E B ~ . .",
          "F# ~ . B +D ~ . .",   "F# ~ . A +C# ~ . .",  "G# ~ . B +D ~ . .",   "G# ~ . E# +C# ~ . .",
          "+C# ~ . A F# ~ . .",  "A ~ . F# D ~ . .",    "+C# ~ . A E ~ . .",   "B ~ . G# E ~ . .",
          "+D ~ . B F# ~ . .",   "+C# ~ . A F# ~ . .",  "+D ~ . B G# ~ . .",   "+C# ~ . G# E# ~ . .",
        }}),

      buildCue("Refraction Run", 148, sync, root, true, crystalProg, makeCrystalDriveStyle(),
        {Patch::Lead, 0.74f, -0.06f, 72, {
          // Sleek driving electro-orchestral momentum for fast Crystal Gates & Magnetron
          "F# . A +C# +E ~ +C# A", "D . F# A +C# ~ A F#", "E . A +C# B ~ A E",   "G# . B +E +D ~ B G#",
          "B . +D +F# +E ~ +D B",  "A . +C# +F# +E ~ +C# A","G# . B +D +F# ~ +D B", "+C# . G# +C# +E# ~ +C# G#",
          // B section: passionate driving anthem
          "+F#! . +E +C# +F# ~ +G# +A", "+F#! . +E +D A ~ +D +F#", "+E! . +C# A +E ~ +F# +E", "+D! . B G# E ~ G# B",
          "+D! . +F# +A +G# ~ +F# +D",  "+C#! . +F# +A +G# ~ +F# +C#", "+D! . +F# +E +D ~ B G#", "+C#! ~ +E# +G# +F#! ~ . .",
        }},
        {Patch::Chime, 0.44f, 0.28f, 72, {
          "+C# . . A . . F# .",  "A . . F# . . D .",    "+C# . . A . . E .",   "B . . G# . . E .",
          "+D . . B . . F# .",   "+C# . . A . . F# .",  "+D . . B . . G# .",   "+C# . . G# . . E# .",
          "+A . . +F# . . +C# .","+F# . . +D . . A .",  "+E . . +C# . . A .",  "+E . . B . . G# .",
          "+F# . . +D . . B .",  "+F# . . +C# . . A .", "+F# . . +D . . B .",  "+G# . . +E# . . +C# .",
        }}),

      buildCue("Diamond Gauntlet", 148, sync, root, true, crystalProg, makeMirraPrismStyle(),
        {Patch::Lead, 0.76f, -0.05f, 72, {
          // Climax approach through the Gate Gauntlet!
          "F# A +C# +F# +E +C# A F#", "D F# A +D +C# A F# D", "E A +C# +E +D +C# A E", "G# B +E +G# +F# +E B G#",
          "B +D +F# +A +G# +F# +D B", "A +C# +F# +A +G# +F# +C# A", "G# B +D +F# +E +D B G#", "+C# E# G# +C# +E# +G# +E# +C#",
          "+F#! ~ +G# +A +G# +F# +E +C#", "+F#! ~ +E +D A ~ +D +F#", "+E! ~ +F# +G# +F# +E +C# A", "+E! ~ +D B G# ~ B +E",
          "+F#! ~ +G# +A +B +A +F# +D",   "+A! ~ +G# +F# +C# ~ +F# +A", "+G#! ~ +F# +D B ~ +D +F#", "+G#! ~ +E# +C# +F#! ~ . .",
        }},
        {Patch::Flute, 0.48f, 0.26f, 72, {
          "+C# ~ +F# ~ +E ~ +C# .", "A ~ +D ~ +C# ~ A .",  "A ~ +E ~ +D ~ +C# .", "B ~ +G# ~ +F# ~ +E .",
          "+D ~ +A ~ +G# ~ +F# .",  "+C# ~ +A ~ +G# ~ +F# .","+D ~ +F# ~ +E ~ +D .", "+C# ~ +E# ~ +G# ~ +E# .",
          "+A ~ +F# ~ +C# ~ +E .",  "+F# ~ +D ~ A ~ +D .", "+E ~ +C# ~ A ~ +C# .", "+E ~ B ~ G# ~ B .",
          "+F# ~ +D ~ B ~ +F# .",   "+A ~ +F# ~ +C# ~ +F# .","+G# ~ +D ~ B ~ +D .", "+G# ~ +E# ~ +F# ~ . .",
        }}),
    }},

    // Warning (8 bars, 148 BPM, F# Minor, syncGroup 3!)
    buildCue("Shattered Crown", 148, sync, root, true, crystalProg, makeWarningStyle(),
      {Patch::Chime, 0.70f, -0.06f, 72, {
        "F#! ~ ~ . +C# . A .",  "D! ~ ~ . A . F# .",   "A! ~ ~ . +E . +C# .",  "G#! ~ ~ . +E . B .",
        "B! ~ ~ . +F# . +D .",  "A! ~ ~ . +F# . +C# .","G#! ~ ~ . +D . B .",   "+C#! ~ G# ~ E# ~ +C# .",
      }},
      {Patch::Brass, 0.50f, 0.22f, 60, {
        "F#! ~ . . . . . .",    "D! ~ . . . . . .",    "A! ~ . . . . . .",     "G#! ~ . . . . . .",
        "B! ~ . . . . . .",     "A! ~ . . . . . .",    "G#! ~ . . B! ~ . .",   "+C#! ~ . . +E#! ~ +G#! .",
      }}, {}, 8),

    // Stage 3 Clear (8 bars, 116 BPM, A Major sunrise resolution!)
    buildCue("Dawn Over Glass", 116, 0, 9, false, crystalClearProg, makeBalladStyle(),
      {Patch::Flute, 0.74f, -0.06f, 72, {
        "+C# ~ B A E ~ A B",    "+C# ~ +E B G# ~ . .",  "A ~ +C# +E +F# ~ +E +C#", "+D ~ +C# A F# ~ . .",
        "B ~ +D +F# +E ~ +D B", "G# ~ B +E +D ~ B .",   "A ~ +D +F# +E ~ +C# A",   "B ~ +C# +E +A! ~ . .",
      }},
      {Patch::Chime, 0.44f, 0.26f, 72, {
        "A ~ . E +C# ~ . .",    "G# ~ . E B ~ . .",    "F# ~ . +C# A ~ . .",   "F# ~ . A +D ~ . .",
        "F# ~ . B +D ~ . .",    "G# ~ . B +E ~ . .",   "F# ~ . A +D ~ . .",    "A ~ +C# ~ +E ~ . .",
      }}, {}, 8),

    // 4 Queen Mirra Boss Waves (ALL share syncGroup 3 + smooth tempo escalation 150 -> 154 -> 158 -> 164!)
    {{
      buildCue("Queen Mirra: Regal Reflection", 150, sync, root, true, crystalProg, makeMirraBaroqueStyle(),
        {Patch::Lead, 0.74f, -0.05f, 72, {
          // Wave 1: aristocratic baroque-electro reflecting shards
          "F#! ~ +C# . B A G# F#", "D! ~ A . F# A +D +C#", "A! ~ +E . +D +C# B A",   "G#! ~ B . +E +D B G#",
          "B! ~ +F# . +E +D +C# B","A! ~ +F# . +E +C# A F#","G#! ~ +D . B G# B +D",  "+C#! ~ +G# . +E# +C# G# E#",
          "+F#! ~ +E +C# A F# A +C#", "+F#! ~ +E +D A F# A +D", "+E! ~ +D +C# A E A +C#", "+E! ~ +D B G# E G# B",
          "+F#! ~ +E +D B F# B +D",   "+A! ~ +G# +F# +C# A +C# +F#", "+G#! ~ +F# +D B G# B +D", "+G#! ~ +E# +C# +F#! ~ . .",
        }},
        {Patch::Chime, 0.46f, 0.26f, 72, {
          ". A ~ . . +C# ~ .",   ". F# ~ . . A ~ .",     ". +C# ~ . . +E ~ .",   ". B ~ . . +E ~ .",
          ". +D ~ . . +F# ~ .",  ". +C# ~ . . +F# ~ .",  ". B ~ . . +D ~ .",     ". +C# ~ . . +G# ~ .",
          ". +C# ~ . . +F# ~ .", ". +D ~ . . +F# ~ .",   ". +C# ~ . . +E ~ .",   ". B ~ . . +E ~ .",
          ". +D ~ . . +F# ~ .",  ". +F# ~ . . +A ~ .",   ". +D ~ . . +G# ~ .",   ". +E# ~ . . +F# ~ .",
        }}, {}, 16, true),

      buildCue("Queen Mirra: Twin Shadows", 154, sync, root, true, crystalProg, makeMirraCloneStyle(),
        {Patch::Lead, 0.72f, -0.26f, 72, {
          // Wave 2: dueling left/right mirror-image canon for fighting your Clone!
          "F# . G# A . +C# . +F#", ". . . . +E +C# A F#",  "E . A +C# . +E . +C#",  ". . . . B G# E G#",
          "B . +C# +D . +F# . +A", ". . . . +F# +C# A F#", "G# . B +D . +F# . +D",  "+C# . E# G# . +C# . .",
          "+F#! . +E +C# +A . +F# .", ". . +F# +E +D A F# .", "+E! . +C# A +G# . +E .", ". . +E +D B G# E .",
          "+F#! . +D B +A . +F# .",   ". . +A +G# +F# +C# A .","+G#! . +F# +D B . +D +F#", "+G#! . +E# +C# +F#! ~ . .",
        }},
        {Patch::Pulse, 0.62f, 0.28f, 72, {
          // Mirror twin answers in stereo canon on the right!
          ". . . . F# G# A +C#",   "+F# . +E +D . A . F#", ". . . . E A +C# +E",    "+E . +D B . G# . E",
          ". . . . B +C# +D +F#",  "+A . +G# +F# . +C# . A",". . . . G# B +D +F#",  ". . +G# +E# +C# G# E# .",
          ". . +F# +E +C# A +C# .","+F#! . +E +D +A . +F# .",". . +E +C# A E A .",   "+E! . +D B +G# . +E .",
          ". . +F# +D B F# B .",   "+A! . +G# +F# +C# . +F# .",". . +G# +F# +D B +D .", ". . +E# +G# +F#! ~ . .",
        }}, {}, 16, true),

      buildCue("Queen Mirra: Kaleidoscope", 158, sync, root, true, crystalProg, makeCrystalDriveStyle(),
        {Patch::Chime, 0.74f, -0.06f, 72, {
          // Wave 3: hypnotic shimmering Hall of Mirrors!
          ". A . +C# . +E +F# ~",  ". F# . A . +C# +D ~",  ". A . +C# . +E +G# ~",  ". G# . B . +D +E ~",
          ". B . +D . +F# +A ~",   ". A . +C# . +F# +A ~", ". B . +D . +F# +G# ~",  ". G# . +C# . +E# +G# ~",
          "+F#! . +C# +A +F# . +E +C#", "+D! . A +F# +D . +C# A", "+E! . +C# +A +E . +C# A", "+E! . B +G# +E . B G#",
          "+F#! . +D +A +F# . +D B",    "+A! . +F# +C# +A . +F# +C#", "+G#! . +F# +D +B . +G# +D", "+G#! . +E# +C# +F#! ~ . .",
        }},
        {Patch::Lead, 0.56f, 0.24f, 72, {
          "F# ~ . . +C# ~ . .",   "D ~ . . A ~ . .",      "A ~ . . +E ~ . .",     "G# ~ . . +E ~ . .",
          "B ~ . . +F# ~ . .",    "A ~ . . +F# ~ . .",    "G# ~ . . +D ~ . .",    "+C# ~ . . +G# ~ . .",
          "A ~ +C# ~ +F# ~ . .",  "F# ~ A ~ +D ~ . .",    "A ~ +C# ~ +E ~ . .",   "G# ~ B ~ +E ~ . .",
          "B ~ +D ~ +F# ~ . .",   "+C# ~ +F# ~ +A ~ . .", "B ~ +D ~ +G# ~ . .",   "+C# ~ +E# ~ +F# ~ . .",
        }}, {}, 16, true),

      buildCue("Queen Mirra: Fractured Starlight", 164, sync, root, true, crystalProg, makeMirraPrismStyle(),
        {Patch::Lead, 0.78f, -0.05f, 72, {
          // Wave 4: ultimate final-boss Prism Cross anthem!
          "F# A +C# +F# +G# +A +G# +F#", "D F# A +D +F# +E +D A",  "E A +C# +E +G# +F# +E +C#", "G# B +E +G# +F# +E +D B",
          "B +D +F# +A +B +A +G# +F#",   "A +C# +F# +A +G# +F# +E +C#", "G# B +D +F# +G# +F# +D B", "+C# E# G# +C# +E# +G# +B +G#",
          "+A! ~ +G# +F# +C# +E +F# +A", "+F#! ~ +E +D A +C# +D +F#", "+G#! ~ +F# +E +C# A +C# +E", "+G#! ~ +F# +E B G# B +E",
          "+B! ~ +A +F# +D B +D +F#",    "+A! ~ +G# +F# +C# +F# +A +C#", "+B! ~ +A +G# +F# +D B +D", "+G#! +E# +C# +G# +F#! ~ . .",
        }},
        {Patch::Brass, 0.52f, 0.24f, 60, {
          "F#! ~ +C# ~ A ~ +C# .", "D! ~ A ~ F# ~ A .",    "A! ~ +E ~ +C# ~ +E .", "G#! ~ +E ~ B ~ +E .",
          "B! ~ +F# ~ +D ~ +F# .", "A! ~ +F# ~ +C# ~ +F# .","G#! ~ +D ~ B ~ +D .",  "+C#! ~ +G# ~ +E# ~ +C# .",
          "F#! ~ +F# ~ +E ~ +C# .","D! ~ +D ~ +C# ~ A .",  "A! ~ +E ~ +F# ~ +E .", "G#! ~ +E ~ +D ~ B .",
          "B! ~ +F# ~ +A ~ +F# .", "A! ~ +F# ~ +A ~ +F# .","G#! ~ +F# ~ +D ~ B .", "+C#! ~ +E# ~ +F#! ~ . .",
        }}, {}, 16, true),
    }}
  };
}

// =====================================================================
// ARCADE / MENU SUITE & COMPLETE GEMINI PACK
// =====================================================================
inline const Soundtrack pack{
  "gemini", "Gemini",

  // Title Screen (122 BPM, F Major, 16 bars, syncGroup 10 — seamlessly blends with Records!)
  buildCue("Twin Stars Over Starpop", 122, 10, 5, false, lobbyProg, makeTitleStyle(),
    {Patch::Lead, 0.74f, -0.06f, 72, {
      // A section: joyful, catchy, hummable signature Starpop melody!
      "A . G F C ~ . F",     "G . A B +D ~ B G",    "G . B +D +E ~ +D B",   "+C ~ A G E ~ . .",
      "A . G F D ~ F A",     "B . A G D ~ G B",     "+C . Bb A G ~ F A",    "G! ~ . E C ~ . .",
      // B section: soaring cosmic chorus!
      "+F! ~ +E +D +C ~ A .","+E! ~ +D B G ~ B +D", "+G! ~ +F +E +D ~ B G", "+E! ~ +D +C A ~ . .",
      "+F! ~ +E +D A ~ +C +D","+E! ~ +D B G ~ B +D", "+F! ~ +E +D +C ~ Bb A", "G! ~ +C! ~ +F! ~ . .",
    }},
    {Patch::Flute, 0.44f, 0.26f, 72, {
      "F ~ . C A ~ . .",     "G ~ . D B ~ . .",     "E ~ . G B ~ . .",      "A ~ . E +C ~ . .",
      "F ~ . A D ~ . .",     "G ~ . B D ~ . .",     "F ~ . A +C ~ . .",     "E ~ . G +C ~ . .",
      "A ~ +C ~ +F ~ . .",   "B ~ +D ~ +E ~ . .",   "B ~ +D ~ +G ~ . .",    "+C ~ +E ~ A ~ . .",
      "A ~ +D ~ +F ~ . .",   "B ~ +D ~ +E ~ . .",   "Bb ~ +D ~ +F ~ . .",   "Bb ~ +C ~ A ~ . .",
    }}),

  // Records / High Scores / Replays (122 BPM, F Major, 16 bars, SAME syncGroup 10 as Title!)
  buildCue("Starlight Arcade Lounge", 122, 10, 5, false, lobbyProg, makeLoungeStyle(),
    {Patch::Flute, 0.70f, -0.08f, 72, {
      ". A G ~ . F E C",     ". G B ~ . +D B G",    ". G B ~ . +D +E B",    ". +C A ~ . G E C",
      ". F A ~ . +C A F",    ". G B ~ . +D B G",    ". A +C ~ . +D +C Bb",  ". G A ~ . E C .",
      "A ~ +C +E +D ~ +C A", "B ~ +D +E +D ~ B G",  "B ~ +D +G +E ~ +D B",  "+C ~ +E +D +C ~ A E",
      "A ~ +C +F +E ~ +D A", "B ~ +D +F +E ~ +D B", "Bb ~ +D +F +E ~ +C A", "G ~ Bb +C A ~ . .",
    }},
    {Patch::Chime, 0.36f, 0.28f, 72, {
      "C ~ . . E ~ . .",     "D ~ . . G ~ . .",     "D ~ . . B ~ . .",      "E ~ . . +C ~ . .",
      "F ~ . . A ~ . .",     "F ~ . . B ~ . .",     "F ~ . . +D ~ . .",     "E ~ . . +C ~ . .",
      "F ~ . . +C ~ . .",    "G ~ . . +D ~ . .",    "G ~ . . +E ~ . .",     "A ~ . . +E ~ . .",
      "A ~ . . +D ~ . .",    "G ~ . . +D ~ . .",    "Bb ~ . . +D ~ . .",    "Bb ~ . . +C ~ . .",
    }}),

  // Victory / All Clear (128 BPM, F Major, 16 bars — triumphant cosmic encore!)
  buildCue("Constellation Encore", 128, 0, 5, false, lobbyProg, makeVictoryStyle(),
    {Patch::Lead, 0.76f, -0.05f, 72, {
      "F A +C +F! ~ +E +D +C", "G B +D +E! ~ +D B G", "E G B +E! ~ +D B G",   "A +C +E +G! ~ +E +C A",
      "F A +D +F! ~ +E +D A",  "G B +D +G! ~ +F +D B", "Bb +D +F +A! ~ +G +F +D", "+E! ~ +D +C G ~ +C +E",
      "+F! ~ +G +A +G +F +E +C", "+G! ~ +F +E +D B G B", "+G! ~ +A +B +A +G +E B", "+A! ~ +G +E +C A +C +E",
      "+F! ~ +G +A +G +F +D A",  "+G! ~ +A +B +A +G +D B", "+F! ~ +G +A +Bb +A +F +D", "+G! ~ +E +C +F! ~ . .",
    }},
    {Patch::Brass, 0.50f, 0.24f, 60, {
      "F! ~ A ~ +C ~ A .",   "G! ~ B ~ +D ~ B .",   "E! ~ G ~ B ~ G .",     "A! ~ +C ~ +E ~ +C .",
      "D! ~ F ~ A ~ F .",    "G! ~ B ~ +D ~ B .",   "Bb! ~ +D ~ +F ~ +D .", "C! ~ G ~ +C ~ G .",
      "F! ~ +C ~ +F ~ +C .", "G! ~ +D ~ +G ~ +D .", "E! ~ B ~ +E ~ B .",    "A! ~ +E ~ +A ~ +E .",
      "D! ~ A ~ +F ~ A .",   "G! ~ +D ~ +G ~ +D .", "Bb! ~ +F ~ +A ~ +F .", "C! ~ +E ~ +F! ~ . .",
    }}),

  // Defeat / Continue (92 BPM, D Minor -> hopeful F cadence, 16 bars)
  buildCue("Shooting Star Rewind", 92, 0, 2, true, defeatProg, makeBalladStyle(),
    {Patch::Flute, 0.70f, -0.06f, 72, {
      "A ~ G F E ~ D .",     "F ~ E D C ~ -Bb .",   "A ~ G F D ~ F .",      "E ~ D C# -A ~ . .",
      "A ~ G F E ~ D .",     "A ~ G E C ~ E .",     "G ~ F D -Bb ~ D .",    "E ~ F G A ~ . .",
      "+D ~ +C A F ~ A +C",  "+D ~ +C Bb F ~ . .",  "+C ~ Bb A G ~ F D",    "E ~ G A E ~ . .",
      "+D ~ +C A F ~ D F",   "+C ~ A G E ~ C E",    "Bb ~ A G F ~ D F",     "G ~ A Bb +C ~ . .",
    }},
    {Patch::Chime, 0.38f, 0.26f, 72, {
      "F ~ . . A ~ . .",     "F ~ . . Bb ~ . .",    "G ~ . . Bb ~ . .",     "E ~ . . A ~ . .",
      "F ~ . . A ~ . .",     "E ~ . . A ~ . .",     "D ~ . . G ~ . .",      "E ~ . . G ~ . .",
      "A ~ . . +D ~ . .",    "Bb ~ . . +D ~ . .",   "G ~ . . +C ~ . .",     "A ~ . . +C# ~ . .",
      "A ~ . . +D ~ . .",    "G ~ . . +C ~ . .",    "F ~ . . Bb ~ . .",     "G ~ . . +C ~ . .",
    }}),

  // 3 Stages
  {candyNebula(), cloudConcert(), crystalPalace()},

  // Custom Gemini SFX bank
  &sfxBank,

  // Studio mastering & blending profile for Gemini
  MixProfile{
    /*reverbMix=*/0.26f,
    /*delayMix=*/0.13f,
    /*warmth=*/0.18f,
    /*sustainCatchup=*/true,
    /*bridgeAccent=*/true,
  },
};

}  // namespace gemini
