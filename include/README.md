# `include/` layout

The game's headers. The folders mirror `src/`, and
[`docs/file_map.md`](../docs/file_map.md) says what each source file does. The SDK
and library headers are in `libs/<library>/include`.

## `game/` — the match REL (what most mods touch)

One header per `src/game/*.c` translation unit, sorted into these subfolders by
gameplay category. If a mod is about actual gameplay, it starts here.

| folder | covers |
|---|---|
| `ball/` | Ball physics — bounce/roll, air↔landed, fair/foul, hit classification, collision, trajectory. |
| `batting/` | Batter at-bat: swing/bunt, contact/hit-type calc, charge and star swings. |
| `pitching/` | Windup, release, curve, pickoffs, pitch selection AI. |
| `baserunning/` | Runner control, base rounding, slides, stats/error bookkeeping. |
| `fielding/` | Catch behavior (diving/running/jumping, bobbles, wall jumps), fielder AI targeting/throw decisions. |
| `camera/` | All in-match camera work: live-ball tracking, replays, pause-menu angles. |
| `animation/` | Central animation dispatch, scene effects/sprites, per-character special animations. |
| `hud/` | Scoreboard, star/score gauges, stadium HUD drawing, icon layer. |
| `math/` | Angle/vector helpers, general transform math. |
| `sound/` | Stadium emitters, ball SFX, at-bat/replay audio cues. |
| `match_setup/` | Not gameplay itself — roster construction, load/transition state, controller input, versus/championship screens. |
| `stadium/` | Per-stadium hazard/gimmick logic (one file per stadium) plus the shared stadium framework. |
| `minigame/` | Per-minigame logic (Star Dash, Chain Chomp Sprint, Bob-omb Derby, etc.) plus shared minigame effects. |
| `challenge/` | The challenge mode's side of a match. |
| `practice/` | Practice mode. |
| `replay/` | Replays. |
| `stats/` | Match statistics. |
| `data_only/` | Only `data_428C.c` is left: a code-less unit of shared `.data` tables (field, hit and fielding constants, challenge tables) with no code owner. |

`UnknownHomes_Game.h` is the catch-all for match-REL globals whose **type** is
known but whose owning file isn't — often the first place to check for game
state you want to read or modify.

## The other folders

| folder | covers |
|---|---|
| `main/` | `main.dol`: the code shared by the menus and the match, and system code such as files, graphics, sound and memory cards. |
| `menus/` | `menus.rel`: the menus and their scenes. |
| `debug/` | `debug.rel`: the developer debug menu, which the game never loads. |
| `static/` | `UnknownHomes_Static.h`: `main.dol` globals whose owning file isn't known. |

## Files here

| file | purpose |
|---|---|
| `mssbTypes.h` | Core struct and type definitions of the game. |
| `types.h` | Base typedefs (`u8`, `s32`, `f32` and so on). |
| `BuildSettings.h` | The version numbers for `#if VERSION` ([`docs/versions.md`](../docs/versions.md)). |
| `HugeAnimStruct.h` | The actor, model and animation state that `main.dol` and every REL share. |
| `header_rep_data.h` | The trig table that many `game.rel` files hold a copy of. |
