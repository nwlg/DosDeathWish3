#!/bin/bash
set -e  

echo "******************************************** generating map, doors. items & semibosses"
# get csvs from map
tiled --export-map csv ../../tools/mapeditor/map.tmx map

python3 ../../tools/mapeditor/processMapCsvs.py map_MainMap.csv map_Doors.csv map.raw
cp map.raw ../../src/bin/MAP/mmap.raw

# items and semibosses map
truncate -s 0 ./itemmap.raw
while IFS=, read -ra values; do
    for value in "${values[@]}"; do
        # Convertir el valor a binario (1 byte) y escribir al archivo
        printf "\\x$(printf %02x $value)" >> "./itemmap.raw"
    done
done < "./map_ItemsAndBosses.csv"
cp itemmap.raw ../../src/bin/MAP/itemmap.raw


echo "******************************************** doors pics"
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


