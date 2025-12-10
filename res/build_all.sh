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


cp prota_running_shooting30x800.raw ../src/bin/pro_1.raw
cp prota_running_shooting_gun_bazooka30x1040.raw ../src/bin/pro_2.raw
cp prota_dying*.raw ../src/bin/pro_0.raw
cp enemy0_running_shooting*.raw ../src/bin/ene0_1.raw
cp enemy0_dying*.raw ../src/bin/ene0_0.raw
cp enemy1_walking_hitting*.raw ../src/bin/ene1_1.raw
cp enemy1_dying*.raw ../src/bin/ene1_0.raw
cp milady_walking_RaisingSkirt*.raw ../src/bin/milady_0.raw
cp actor_explosion_dying*.raw ../src/bin/explosio.raw
cp dashboard*.raw ../src/bin/dboard.raw
cp weapons_dashboard*.raw ../src/bin/weapons.raw
cp oldLady_walking_hitting*.raw ../src/bin/oldLdy_1.raw
cp oldLady_dying*.raw ../src/bin/oldLdy_0.raw
cp loading_screen_logo*.raw ../src/bin/opening.raw
cp enemy2_running_attacking*.raw ../src/bin/ene2_1.raw
cp enemy2_dying*.raw ../src/bin/ene2_0.raw
cp doctor_running_catching*.raw ../src/bin/doctor_0.raw
cp poli_running_shooting*.raw ../src/bin/poli_1.raw
cp poli_dying*.raw ../src/bin/poli_0.raw
cp tele_new_broken*.raw ../src/bin/tele_0.raw
cp chair_new_broken*.raw ../src/bin/chair_0.raw
cp table_new_broken*.raw ../src/bin/table_0.raw
cp boss_sitting_dying*.raw ../src/bin/boss_0.raw
cp collectable_items*.raw ../src/bin/items.raw
cp bulletproofVest*.raw ../src/bin/bulletPV.raw
cp font6x258.raw ../src/bin/font6x6.raw
cp fontb6x258.raw ../src/bin/fontb6x6.raw
cp injuryBarEmpty*.raw ../src/bin/barEmpty.raw
cp injuryBarFull*.raw ../src/bin/barFull.raw
cp compass*.raw ../src/bin/compass.raw
cp x*.raw ../src/bin/x.raw

