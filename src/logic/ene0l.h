#ifndef ENE0L_H
#define ENE0L_H


#define STATUS_ENE0_RUNNING                  0       //Fixed. Status 0 must alway be the BAU
#define STATUS_ENE0_BEFORE_SHOOTING          1
#define STATUS_ENE0_SHOOTING                 2
#define STATUS_ENE0_AFTER_SHOOTING           3
#define STATUS_ENE0_HURT_START               4
#define STATUS_ENE0_EXPLODE                  5
#define STATUS_ENE0_HURT_0                   6
#define STATUS_ENE0_HURT_1                   7
#define STATUS_ENE0_DESINTEGRATION_BODY_1    8
#define STATUS_ENE0_DESINTEGRATION_BODY_2    9
#define STATUS_ENE0_DEAD                     10
#define STATUS_ENE0_ATTENDING                11


#define ENE0_SPEED 0x0100
#define ENE0_SHOOTING_FRAMES 10

#define ENE0_HURT_FRAMES 10

void enemy0LogicInit(int i);

void enemy0LogicUpdate(int i);

void enemy0KillLogic(int i);

void enemy0UpdateScenesLogic(int i);

void enemy0UpdateScenesLogicCore(int i);

#endif
