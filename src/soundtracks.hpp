#pragma once
#include "gemini.hpp"
#include "opus.hpp"
#include "sol.hpp"
#include "sfx.hpp"
#include <string_view>

// Add a pack's header and register its immutable Soundtrack here. Scene routing, SFX lookup,
// and the mixer only use the shared contracts in score.hpp and sfx.hpp. Packs can use
// composer.hpp or any custom authoring method (Opus uses opus_arrange.hpp), supply unrelated
// instrumentation/tempos, and optionally provide their own SfxBank and MixProfile. Opt-in
// hooks: Cue::phraseBars lands chapter changes on phrase ends; SfxLayers::keyShift tunes
// effects to the playing cue's key.
inline constexpr const Soundtrack *soundtracks[] = {&gemini::pack, &sol::pack, &opus::pack};
inline const Soundtrack *activeSoundtrack = soundtracks[0];

inline const Soundtrack &soundtrack() { return *activeSoundtrack; }

inline void setSoundtrack(const Soundtrack *pack) {
  if (!pack) return;
  activeSoundtrack = pack;
  Audio.setMixProfile(pack->mix);
}

inline bool selectSoundtrack(std::string_view id) {
  for (auto *pack : soundtracks) {
    if (id == pack->id) { setSoundtrack(pack); return true; }
  }
  return false;
}

inline void sfx(std::string_view name, double arg = 0) {
  playSfxFromBank(soundtrack().sfx, name, arg);
}
