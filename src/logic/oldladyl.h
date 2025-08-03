#ifndef OLDLADYL_H
#define OLDLADYL_H


#define STATUS_OLDLADY_WALKING                   0      //Fixed. Status 0 must alway be the BAU
#define STATUS_OLDLADY_HURT_START                1
#define STATUS_OLDLADY_EXPLODE                   2
#define STATUS_OLDLADY_HURT_0                    3
#define STATUS_OLDLADY_HURT_1                    4  
#define STATUS_OLDLADY_HURT_2                    5
#define STATUS_OLDLADY_HURT_3                    6
#define STATUS_OLDLADY_FAITH_START               7
#define STATUS_OLDLADY_FAITH_0                   8
#define STATUS_OLDLADY_FAITH_1                   9
#define STATUS_OLDLADY_FAITH_2                   10
#define STATUS_OLDLADY_FAITH_3                   11
#define STATUS_OLDLADY_FAITH_4                   12
#define STATUS_OLDLADY_ATTACKED                  13
#define STATUS_OLDLADY_DESINTEGRATION_BODY_1     14
#define STATUS_OLDLADY_DESINTEGRATION_BODY_2     15
#define STATUS_OLDLADY_DEATH                     16
#define STATUS_OLDLADY_ATTENDING                 17
#define STATUS_OLDLADY_SWINGING_LOOP_0           18
#define STATUS_OLDLADY_SWINGING_LOOP_1           19

#define OLDLADY_SPEED 0x0070

#define OLDLADY_HURT_FRAMES 7           //10
#define OLDLADY_FAITH_FRAMES 11


void oldladyLogicInit(int i);

void oldladyLogicUpdate(int i);

void oldladyKillLogic(int i);

void oldladyUpdateScenesLogic(int i);

void oldladyUpdateScenesLogicCore(int i);

#endif
