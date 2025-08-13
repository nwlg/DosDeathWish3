#!/bin/bash
../tools/getPalette.sh loading_screen_logo.bmp
mv palette.bin openpal.bin
../tools/getPalette.sh dashboard.bmp
rm bitmap.bin
python3 ../tools/getBitmap.py prota_running_shooting.bmp
python3 ../tools/getBitmap.py prota_running_shooting_gun_bazooka.bmp
python3 ../tools/getBitmap.py prota_dying.bmp
python3 ../tools/getBitmap.py enemy0_running_shooting.bmp
python3 ../tools/getBitmap.py enemy0_dying.bmp
python3 ../tools/getBitmap.py enemy1_walking_hitting.bmp
python3 ../tools/getBitmap.py enemy1_dying.bmp
python3 ../tools/getBitmap.py milady_walking_RaisingSkirt.bmp
python3 ../tools/getBitmap.py actor_explosion_dying.bmp
python3 ../tools/getBitmap.py dashboard.bmp
python3 ../tools/getBitmap.py weapons_dashboard.bmp
python3 ../tools/getBitmap.py oldLady_walking_hitting.bmp
python3 ../tools/getBitmap.py oldLady_dying.bmp
python3 ../tools/getBitmap.py loading_screen_logo.bmp
python3 ../tools/getBitmap.py enemy2_running_attacking.bmp
python3 ../tools/getBitmap.py enemy2_dying.bmp
python3 ../tools/getBitmap.py doctor_running_catching.bmp
python3 ../tools/getBitmap.py poli_running_shooting.bmp
python3 ../tools/getBitmap.py poli_dying.bmp
python3 ../tools/getBitmap.py tele_new_broken.bmp
python3 ../tools/getBitmap.py chair_new_broken.bmp
python3 ../tools/getBitmap.py table_new_broken.bmp
python3 ../tools/getBitmap.py boss_sitting_dying.bmp
python3 ../tools/getBitmap.py collectable_items.bmp
python3 ../tools/getBitmap.py bulletproofVest.bmp
python3 ../tools/getBitmap.py font.bmp
python3 ../tools/getBitmap.py fontb.bmp
python3 ../tools/getBitmap.py injuryBarEmpty.bmp
python3 ../tools/getBitmap.py injuryBarFull.bmp
python3 ../tools/getBitmap.py compass.bmp
python3 ../tools/getBitmap.py x.bmp






