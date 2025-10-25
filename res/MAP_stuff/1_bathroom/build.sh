#!/bin/bash

rm *.raw 2>/dev/null

set -e 

python3 ../../../tools/getBitmap.py bathroom_center_closed.bmp
python3 ../../../tools/getBitmap.py bathroom_left_right_closed.bmp
python3 ../../../tools/getBitmap.py bathroom_left_right_open.bmp

cp bathroom_center_closed*.raw ../../../src/bin/MAP/baccl.raw
cp bathroom_left_right_closed*.raw ../../../src/bin/MAP/balrcl.raw
cp bathroom_left_right_open*.raw ../../../src/bin/MAP/balrop.raw
