#ifndef MILADYL_H
#define MILADYL_H


#define STATUS_MILADY_WALKING           0           //Fixed. Status 0 must alway be the BAU
#define STATUS_MILADY_RAISING_SKIRT_0   1
#define STATUS_MILADY_RAISING_SKIRT_1   2
#define STATUS_MILADY_JUST_WAIT         3

#define MILADY_SPEED 0x0092
#define MILADY_INIT_RAISE_SKIRT 250
#define MILADY_RAISING_SKIRT 25

#define MILADY_TIME_BE_REMOVED 60*40 // frames to be removed after being caught

void miladyLogicInit(int i);

void miladyLogicUpdate(int i);

void miladyWalkAgain(int i);

void miladyKillLogic(int i);

void miladyUpdateScenesLogic(int i);

void miladyUpdateScenesLogicCore(int i);

#endif
