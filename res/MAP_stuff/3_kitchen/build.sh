#!/bin/bash
rm *.raw 2>/dev/null
set -e 

python3 ../../../tools/getBitmap.py kitchen_center_closed.bmp
python3 ../../../tools/getBitmap.py kitchen_left_right_closed.bmp
python3 ../../../tools/getBitmap.py kitchen_left_right_open.bmp

cp kitchen_center_closed*.raw ../../../src/bin/MAP/kiccl.raw
cp kitchen_left_right_closed*.raw ../../../src/bin/MAP/kilrcl.raw
cp kitchen_left_right_open*.raw ../../../src/bin/MAP/kilrop.raw
