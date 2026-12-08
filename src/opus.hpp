// Opus — original score and sound effects for STARPOP PANIC!
//
// Every cue is composed with opus_arrange.hpp from chord symbols, groove patterns and tracker
// melodies. Blending rules the songs follow:
//  - A stage keeps one tempo and closely related keys, so every handoff keeps the beat and
//    no handoff needs the muffled cut used between distant keys.
//  - Flight songs mark 4-bar phrases (Cue::phraseBars): a chapter change waits for the end of
//    the phrase, where each song plays a turnaround fill, and the next song enters on its
//    downbeat crash.
//  - A boss's warning and its waves share one chord grid and sync group, so a new wave picks
//    up at the same bar with held chords caught up; final waves glide the tempo up.
//  - The Maestro conducts his movements beat by beat, so they start on their own downbeats.
//  - Stage clears and the victory quote the sunrise motif from the title.
#pragma once
#include "opus_candy.hpp"
#include "opus_cloud.hpp"
#include "opus_crystal.hpp"
#include "opus_menus.hpp"
#include "opus_sfx.hpp"

namespace opus {

inline const Soundtrack pack{
    "opus", "Opus",
    compose(menus::firstLight()),
    compose(menus::afterglowArcade()),
    compose(menus::endlessDaylight()),
    compose(menus::insertCoin()),
    {
        StageScore{{compose(candy::sugarCometExpress()), compose(candy::taffySwitchback()), compose(candy::gumdropGravity())},
                   compose(candy::sweetToothAlarm()),
                   compose(candy::sweetVictoryLap()),
                   {compose(candy::gumballVolley()), compose(candy::sugarRushSpiral()),
                    compose(candy::jawbreakerJam()), compose(candy::pinballPanic())}},
        StageScore{{compose(cloud::stratusSoundcheck()), compose(cloud::cumulusFunkParade()), compose(cloud::silverLiningSerenade())},
                   compose(cloud::lightsDownBatonUp()),
                   compose(cloud::standingOvation()),
                   {compose(cloud::grandOverture()), compose(cloud::pianoRollRhapsody()),
                    compose(cloud::offbeatOpera()), compose(cloud::crescendoWithoutEnd())}},
        StageScore{{compose(crystal::prismApproach()), compose(crystal::mirrorGateMarch()), compose(crystal::throneOfRefraction())},
                   compose(crystal::herMajestyApproaches()),
                   compose(crystal::shardsOfDaylight()),
                   {compose(crystal::mirrorWard()), compose(crystal::doppelganger()),
                    compose(crystal::hallOfMirrors()), compose(crystal::prismCrossing())}},
    },
    &effects::sfx,
    MixProfile{.16f, .07f, .10f, true, true},
};

}  // namespace opus
