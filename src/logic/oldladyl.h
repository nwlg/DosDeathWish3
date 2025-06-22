#ifndef OLDLADYL_H
#define OLDLADYL_H


#define STATUS_OLDLADY_WALKING                   0      //Fixed. Status 0 must alway be the BAU
#define STATUS_OLDLADY_HURT_START                1
#define STATUS_OLDLADY_HURT_0                    2
#define STATUS_OLDLADY_HURT_1                    3   
#define STATUS_OLDLADY_FAITH_START               4
#define STATUS_OLDLADY_FAITH_0                   5
#define STATUS_OLDLADY_FAITH_1                   6
#define STATUS_OLDLADY_FAITH_2                   7
#define STATUS_OLDLADY_FAITH_3                   8
#define STATUS_OLDLADY_FAITH_4                   9
#define STATUS_OLDLADY_ATTACKED                  10
#define STATUS_OLDLADY_DEATH                     11

#define OLDLADY_SPEED 0x0070

#define OLDLADY_HURT_FRAMES 10
#define OLDLADY_FAITH_FRAMES 11


void oldladyLogicInit(int i);

void oldladyLogicUpdate(int i);

void oldladyKillLogic(int i);

void oldladyUpdateScenesLogic(int i);

void oldladyUpdateScenesLogicCore(int i);

#endif
