#ifndef ENE2L_H
#define ENE2L_H

#define STATUS_ENE2_WALKING                  0           //Fixed. Status 0 must alway be the BAU
#define STATUS_ENE2_HITTING_0                1
#define STATUS_ENE2_HITTING_1                2
#define STATUS_ENE2_HITTING_COOLDOWN         3
#define STATUS_ENE2_HURT_START               4
#define STATUS_ENE2_EXPLODE                  5
#define STATUS_ENE2_HURT_0                   6
#define STATUS_ENE2_HURT_1                   7
#define STATUS_ENE2_DESINTEGRATION_BODY_1    8
#define STATUS_ENE2_DESINTEGRATION_BODY_2    9
#define STATUS_ENE2_DEAD                     10
#define STATUS_ENE2_ATTENDING                11

#define ENE2_MAX_STEPS 149
#define ENE2_SPEED 0x0100
#define ENE2_HITTING_FRAMES 10

#define ENE2_HURT_FRAMES 10

void enemy2LogicInit(int i);

void enemy2LogicUpdate(int i);

void enemy2KillLogic(int i);

void enemy2UpdateScenesLogic(int i);

void enemy2UpdateScenesLogicCore(int i);

unsigned char checkIfCollides2(int i);

#endif
