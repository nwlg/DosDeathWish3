#!/bin/bash
cd "$(dirname "$0")" || exit 1

dosbox -conf ./dosbox.conf \
  -c "mount c ../src" \
  -c "c:" \
  -c "ddw3.exe"
