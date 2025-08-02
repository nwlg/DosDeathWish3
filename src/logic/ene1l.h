#ifndef ENE1L_H
#define ENE1L_H

#define STATUS_ENE1_WALKING                  0           //Fixed. Status 0 must alway be the BAU
#define STATUS_ENE1_HITTING_0                1
#define STATUS_ENE1_HITTING_1                2
#define STATUS_ENE1_HITTING_COOLDOWN         3
#define STATUS_ENE1_HURT_START               4
#define STATUS_ENE1_EXPLODE                  5
#define STATUS_ENE1_HURT_0                   6
#define STATUS_ENE1_HURT_1                   7
#define STATUS_ENE1_DESINTEGRATION_BODY_1    8
#define STSTUS_ENE1_DESINTEGRATION_BODY_2    9
#define STATUS_ENE1_DEAD                     10
#define STATUS_ENE1_ATTENDING                11

#define ENE1_MAX_STEPS 149
#define ENE1_SPEED 0x0100
#define ENE1_HITTING_FRAMES 10

#define ENE1_HURT_FRAMES 10

void enemy1LogicInit(int i);

void enemy1LogicUpdate(int i);

void enemy1KillLogic(int i);

void enemy1UpdateScenesLogic(int i);

void enemy1UpdateScenesLogicCore(int i);

unsigned char checkIfCollides(int i);

#endif
