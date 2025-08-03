#ifndef POLI_H
#define POLI_H

#define STATUS_POLI_RUNNING                  0           //Fixed. Status 0 must alway be the BAU
#define STATUS_POLI_SHOOTING_0               1
#define STATUS_POLI_SHOOTING_1               2
#define STATUS_POLI_SHOOTING_2               3
#define STATUS_POLI_RUN_AGAIN                4
#define STATUS_POLI_HURT_0                   5
#define STATUS_POLI_EXPLODE                  6
#define STATUS_POLI_HURT_1                   7
#define STATUS_POLI_HURT_2                   8
#define STATUS_POLI_DESINTEGRATION_BODY_1    9
#define STATUS_POLI_DESINTEGRATION_BODY_2    10
#define STATUS_POLI_DEAD                     11
#define STATUS_POLI_ATTENDING                12   


#define POLI_SPEED                     0x0100
#define POLI_SHOOTING_FRAMES           10 

#define POLI_HURT_FRAMES               10


void poliLogicInit(int i);

void poliLogicUpdate(int i);

void poliKillLogic(int i);

void poliUpdateScenesLogic(int i);

void poliUpdateScenesLogicCore(int i);


#endif
