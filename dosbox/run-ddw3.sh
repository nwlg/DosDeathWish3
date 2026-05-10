#!/bin/sh
set -eu

# Steam and other launchers may start this script from a different working
# directory. DOSBOX.CONF mounts "." as C:, so run DOSBox from the game package.
GAME_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$GAME_DIR"

if command -v dosbox >/dev/null 2>&1; then
    exec dosbox -conf dosbox.conf
fi

if command -v dosbox-x >/dev/null 2>&1; then
    exec dosbox-x -conf dosbox.conf
fi

if command -v flatpak >/dev/null 2>&1; then
    if flatpak info com.dosbox.DOSBox >/dev/null 2>&1; then
        exec flatpak run com.dosbox.DOSBox -conf "$GAME_DIR/dosbox.conf"
    fi

    if flatpak info com.dosbox_x.DOSBox-X >/dev/null 2>&1; then
        exec flatpak run com.dosbox_x.DOSBox-X -conf "$GAME_DIR/dosbox.conf"
    fi
fi

echo "DOSBox not found. Install dosbox or dosbox-x, then run this launcher again." >&2
exit 1
