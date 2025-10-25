#!/bin/bash

rm *.raw 2>/dev/null
set -e 

python3 ../../../tools/getBitmap.py sittingroom_center_closed.bmp
python3 ../../../tools/getBitmap.py sittingroom_left_right_closed.bmp
python3 ../../../tools/getBitmap.py sittingroom_left_right_open.bmp



cp sittingroom_center_closed*.raw ../../../src/bin/MAP/siccl.raw
cp sittingroom_left_right_closed*.raw ../../../src/bin/MAP/silrcl.raw
cp sittingroom_left_right_open*.raw ../../../src/bin/MAP/silrop.raw
