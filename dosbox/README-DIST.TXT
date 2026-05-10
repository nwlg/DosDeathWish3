DOS Death Wish 3 distribution
=============================

Files in this directory are enough to run the game without the source tree.

Contents:

- DDW3.EXE: game executable.
- DOS4GW.EXE: DOS extender required by the executable.
- BIN\: runtime graphics, map, music, and sound assets.
- START.BAT: DOS startup script.
- DOSBOX.CONF: DOSBox/DOSBox-X configuration that mounts this directory as C:.

Run with DOSBox or DOSBox-X from this directory:

  dosbox -conf dosbox.conf

If you mount this directory manually as C:, run:

  START.BAT
