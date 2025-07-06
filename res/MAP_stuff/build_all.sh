#!/bin/bash
set -e  

python3 ../../tools/getBitmap.py map_colors.bmp
cp map_colors24x18.raw ../../src/bin/MAP/mmap.raw
python3 ../../tools/getBitmap.py doors.bmp
cp doors24x160.raw ../../src/bin/MAP/doors.raw


pushd . >/dev/null
echo "******************************************** rebuilding 0_street"
cd $(dirname "$0")/0_street/
./build.sh
popd >/dev/null

pushd . >/dev/null
echo "******************************************** rebuilding 1_bathroom"
cd $(dirname "$0")/1_bathroom/
./build.sh
popd >/dev/null

pushd . >/dev/null
echo "******************************************** rebuilding 2_sittingroom"
cd $(dirname "$0")/2_sittingroom/
./build.sh
popd >/dev/null

pushd . >/dev/null
echo "******************************************** rebuilding 3_kitchen"
cd $(dirname "$0")/3_kitchen/
./build.sh
popd >/dev/null


