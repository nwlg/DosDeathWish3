#!/bin/bash
../TOOLS/getPalette.sh dashboard.bmp
rm bitmap.bin
python3 ../TOOLS/getBitmap.py dashboard.bmp
python3 ../TOOLS/getBitmap.py enemy0_sprites.bmp
python3 ../TOOLS/getBitmap.py prota_sprites.bmp


