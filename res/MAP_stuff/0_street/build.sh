#!/bin/bash
set -e 

python3 ../../../tools/getBitmap.py street_left_right_open.bmp
python3 ../../../tools/getBitmap.py street_left_right_open2.bmp
python3 ../../../tools/getBitmap.py street_left_right_closed.bmp
python3 ../../../tools/getBitmap.py street_left_right_closed2.bmp
python3 ../../../tools/getBitmap.py street_center_open.bmp
python3 ../../../tools/getBitmap.py street_center_open2.bmp
python3 ../../../tools/getBitmap.py street_center_closed.bmp
python3 ../../../tools/getBitmap.py street_center_closed2.bmp
python3 ../../../tools/getBitmap.py steet_down.bmp

# cp street_left_right_open*.raw ../../../src/bin/MAP/stlrop.raw
# cp street_left_right_closed*.raw ../../../src/bin/MAP/stlrcl.raw
# cp street_center_open*.raw ../../../src/bin/MAP/stcop.raw
# cp street_center_closed*.raw ../../../src/bin/MAP/stccl.raw
# cp steet_down*.raw ../../../src/bin/MAP/stdo.raw
