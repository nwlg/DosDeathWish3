# Codex Project Notes

## Project

DOS Death Wish 3 is an MS-DOS game intended to run under DOSBox-X.

The code is C for Open Watcom 2, cross-compiled from Linux. Runtime assets live
under `src/bin`; source art and conversion scripts live mostly under `res` and
`tools`.

## Build

Builds must be run from `src`.

Before the first build in a new shell session, load the Open Watcom environment:

```sh
. ../../../set_env.sh
```

Then compile with:

```sh
./w.sh
```

The environment setup only needs to be sourced once per shell session.

## Run/Test

The game is tested in DOSBox-X, not plain DOSBox.

Start the development emulator from:

```sh
cd ~/GAMES/DOSBOX/DEVLINUX
./start_devenv.sh
```

The script mounts this project as `C:` and enters `C:\src`. Once the emulator is
open, run:

```bat
ddw3.exe
```

Plain DOSBox currently hangs because of Sound Blaster access. Prefer DOSBox-X
for normal testing until that is investigated.

Codex can check for a running DOSBox-X process with `pgrep -af 'dosbox|dosbox-x'`.
In this environment, GUI access may require escalation, but `xdotool` can locate
the DOSBox-X window and can likely be used for basic interaction such as focusing
the emulator and sending keystrokes.

There does not appear to be an existing DOSBox/DOSBox-X MCP server installed.
DOSBox-X does have a GameLink feature (`src/gamelink` in the DOSBox-X source)
that exposes frame data, input, and memory peeks via local shared memory and a
mutex. A future MCP server could wrap either:

- `xdotool`/X11 for simple black-box window control and screenshots.
- DOSBox-X GameLink for a deeper integration with framebuffer, input, and memory
  inspection, at the cost of launching DOSBox-X with GameLink-specific config.

Known future debugging/work items:

- Sound Blaster access hangs in plain DOSBox.
- Keyboard input is not fully reliable and needs debugging.
- Main game loop/end-state handling needs improvement: when the final boss kills
  the player, the game should return to the presentation screen and allow a new
  start.

## Layout

- `src/main.c`: DOS entry point, keyboard ISR, main loop, framebuffer update.
- `src/glmain.c`: global game status state machine.
- `src/gslgame.c`: game substates, scroll, actors update, HUD, spawning.
- `src/actors.c` and `src/actors.h`: actor table, sprite table, callbacks.
- `src/logic/`: per-actor behavior modules.
- `src/map.c`: map resource loading, street rendering, minimap.
- `src/video.c`: MCGA mode 13h, palette, blitting, sprite drawing.
- `src/sound.c`: Sound Blaster samples and OPL VGM playback.
- `doc/DESIGN.md`: high-level design and map format notes.
