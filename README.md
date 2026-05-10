<img src="doc/PICS/deathwish3msdos.png" alt="Death Wish 3 MSDOS" width="300">

# DOS Death Wish 3

DOS Death Wish 3 is an MS-DOS game built with Open Watcom 2 and intended to run
under DOSBox-X during development.

<img src="doc/PICS/gameplay.png" alt="DOS Death Wish 3 gameplay screenshot" width="500">

## Loading Screen

| Source logo artwork | Current loading screen |
| --- | --- |
| <img src="doc/PICS/loadscr.png" alt="Source logo artwork" width="300"> | <img src="res/loading_screen_logo.bmp" alt="Current loading screen" width="400"> |

## Documentation

- [Design document](doc/DESIGN.md)
- [Technical document](doc/TECHNICAL.md)

## Requirements

- Linux development shell.
- Open Watcom 2 installed in the parent development tree.
- DOSBox-X for the recommended runtime.
- DOSBox for compatibility testing.

The project expects the surrounding development tree layout used by this repo:

```text
~/GAMES/DOSBOX/DEVLINUX/
  open-watcom-2/
  set_env.sh
  start_devenv.sh
  projects/dosdeathwish3/
```

## Build

Builds must be run from `src`.

From the repository root:

```sh
cd src
. ../../../set_env.sh
./w.sh
```

The Open Watcom environment only needs to be sourced once per shell session. The
build output is:

```text
src/ddw3.exe
```

`src/w.sh` runs `wmake clean` and then `wmake`. The makefile compiles with
`wcc386` and links with `wcl386` using DOS/4G.

## Run With DOSBox-X

DOSBox-X is the recommended development emulator.

From the development tree root:

```sh
cd ~/GAMES/DOSBOX/DEVLINUX
./start_devenv.sh
```

The script:

- Starts `dosbox-x` if it is not already running.
- Mounts this project as `C:`.
- Enters `C:\src`.
- Runs `C:\dosboot\autoexec.bat`, which sets the DOS-side Watcom environment.

Once DOSBox-X is open, run:

```bat
ddw3.exe
```

## Run With DOSBox

Plain DOSBox is useful for compatibility testing.

The repo includes a DOSBox launcher and config:

```sh
./dosbox/start.sh
```

That script runs:

```sh
dosbox -conf ./dosbox.conf \
  -c "mount c ../src" \
  -c "c:" \
  -c "ddw3.exe"
```

The DOSBox Sound Blaster configuration lives in `dosbox/dosbox.conf` and is set
for the hardcoded game ports:

```ini
[sblaster]
sbtype=sb16
sbbase=220
irq=7
dma=1
hdma=5
sbmixer=true
oplmode=auto
oplemu=default
oplrate=44100
```

Manual DOSBox run from `src` is also possible:

```sh
cd src
dosbox -conf ../dosbox/dosbox.conf -c "mount c ." -c "c:" -c "ddw3.exe"
```

## Distribution Build

The distributable tree is generated in `dist`. Generated files in that
directory are not committed to git, except for `dist/.gitkeep`.

Generate a distribution from the repository root with:

```sh
cd src
. ../../../set_env.sh
wmake dist
```

This rebuilds `src/ddw3.exe` if needed and prepares:

```text
dist/
  ddw3.exe
  dos4gw.exe
  START.BAT
  dosbox.conf
  README.TXT
  bin/
    ...
```

The `dist` directory is the copyable package: it contains the executable, the
DOS/4G extender, all runtime resources, a DOS startup batch file, and a
DOSBox/DOSBox-X config. It does not include source code, object files, source
art, or tools.

To test the generated package:

```sh
cd ../dist
dosbox -conf dosbox.conf
```

To clean generated distribution files:

```sh
cd ../src
wmake dist-clean
```

## Notes

- Runtime assets are loaded from `src/bin`, so the DOS current directory must be
  `C:\` when `src` itself is mounted as `C:`, or `C:\src` when the whole repo is
  mounted as `C:`.
- DOSBox-X is currently the normal test target.
- Plain DOSBox may expose stricter Sound Blaster/DMA behavior, so keep testing
  both after audio changes.

## Credits

DOS Death Wish 3 is developed by **DiHalt Studios**:

- Fernando Garcia
- Clemente Tiñena

The game includes a main theme remake by **Manuel de Miguel**, based on the
original theme by [Ben Daglish](https://en.wikipedia.org/wiki/Ben_Daglish).

This project is a remake inspired by Gremlin Graphics' original
[Death Wish 3 video game](https://en.wikipedia.org/wiki/Death_Wish_3_%28video_game%29).
