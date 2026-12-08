# STARPOP PANIC!

A native arcade shoot-'em-up in C++17 and SDL2. Three pilots, three stages, four difficulty tiers, an entirely synthesized soundtrack, and local high scores and replays.

## Features

- **Three pilots** with distinct weapons and specials
- **Three stages**, each with its own boss: Candy Nebula → Gumball Grande, Cloud Concert → Maestro, Crystal Palace → Queen Mirra
- **Four difficulties** — EASY, NORMAL, HARD, PANIC — adding bullet speed, density, tougher enemies, and reinforcement waves
- **Arcade scoring** with chains, gems, coins, extends, and up to three continues
- **Local records**: per-difficulty high score tables plus five replay slots
- **Three soundtracks** (Gemini, Sol, Opus) generated at runtime, with a built-in music player and per-stage scene routing
- **Keyboard, gamepad, and touch** input; vertical (TATE) or horizontal display, toggled at any time

## Requirements

- A C++17 compiler (`g++` or `clang++`)
- SDL2 development files (`sdl2-config` must be on `PATH`)

On Arch Linux: `sudo pacman -S base-devel sdl2`
On Debian/Ubuntu: `sudo apt install build-essential libsdl2-dev`

## Build and run

```sh
./build.sh
./starpop
```

`build.sh` compiles `src/main.cpp` into `./starpop`. The `StarpopPanic.desktop` file launches the built game from a desktop environment.

## Controls

| Action             | Keyboard                          | Gamepad                       |
| ------------------ | --------------------------------- | ----------------------------- |
| Move               | Arrow keys / WASD                 | D-pad / left stick            |
| Fire               | Automatic                         | Automatic                     |
| Special            | X / Space / K / C                 | A / X / Y                     |
| Focus (slow move)  | Shift                             | B / LB / RB / right trigger   |
| Confirm            | Enter / Z / J                     | A / Start                     |
| Pause              | Esc / P                           | Start                         |
| Back               | Esc / Backspace                   | B                             |
| Mute               | M                                 | —                             |
| Repeat track       | R                                 | Y                             |
| Fullscreen         | F11 / Alt+Enter                   | —                             |
| Orientation        | F2                                | —                             |
| Quit               | Q                                 | —                             |

Focus tightens your shot spread and slows movement. Each pilot's special is charged by the meter shown in the HUD.

## Pilots

| Pilot | Weapon        | Special       | Notes                                              |
| ----- | ------------- | ------------- | -------------------------------------------------- |
| NOVA  | Spread shot   | Mirror Shield | Reflects bullets back at enemies                   |
| LUMA  | Homing stars  | Stopwatch     | Freezes enemies; frozen shots turn into gems       |
| ZAP   | Piercing laser| Blink Dash    | Three charges; dashes through danger               |

## Stages

| # | Stage           | Boss           |
| - | --------------- | -------------- |
| 1 | Candy Nebula    | Gumball Grande |
| 2 | Cloud Concert   | Maestro        |
| 3 | Crystal Palace  | Queen Mirra    |

Enemy gimmicks are introduced with one-line tips the first time they appear.

## Scoring and records

- Destroying enemies drops gems and coins; collect them to build score and power.
- Extends are awarded at 60,000, 160,000, 320,000, and 520,000 points.
- A run ends after three continues. Clearing all three stages wins.
- High scores are kept separately per difficulty.
- Finished runs are recorded; replay from the **REPLAYS** menu to watch them with routing and scoring intact.

## Soundtracks

Three complete packs ship in the binary and are synthesized live — no audio assets are loaded:

- **Gemini** (default)
- **Sol**
- **Opus**

Pick one from **SETTINGS**; the title, stage, boss, results, and menu cues change with it. **MUSIC** opens a player for browsing every cue in the active pack.

## Command line

```
--fullscreen        start fullscreen (F11 / Alt+Enter toggles)
--vertical          vertical (TATE) screen
--horizontal        horizontal screen
--soundtrack ID     play this soundtrack for the session (gemini, sol, opus)
--difficulty D      preselect EASY (default), NORMAL, HARD, or PANIC
--music             open the soundtrack player without starting a run
```

Developer/debug flags: `--stage N`, `--char N`, `--god`, `--auto`, `--boss`, `--speed N`, `--size W H`, `--sim N`, `--screenshot FILE FRAMES`, `--help`.

## Save data

Settings, score tables, and replays live in SDL's per-user preference directory (usually `~/.local/share/starpop/starpop-panic/` on Linux). Deleting that directory resets all local records.

## License

BSD 2-Clause. See [LICENSE](LICENSE).
