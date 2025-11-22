#ifndef PROTAL_H
#define PROTAL_H


#define STATUS_PROTA_PLAYER_CONTROL         0           //Fixed. Status 0 must alway be the BAU
#define STATUS_PROTA_HURT_START             1
#define STATUS_PROTA_HURT_0                 2
#define STATUS_PROTA_HURT_1                 3
#define STATUS_PROTA_SHOOTING_0             4
#define STATUS_PROTA_SHOOTING_1             5
#define STATUS_PROTA_SHOOTING_2             6
#define STATUS_PROTA_SHOOTING_3             7
#define STATUS_PROTA_DYING_0                8
#define STATUS_PROTA_DYING_1                9
#define STATUS_PROTA_NO_AMMO_0              10
#define STATUS_PROTA_NO_AMMO_1              11
#define STATUS_PROTA_NO_AMMO_2              12


#define PROTA_HURT_FRAMES 10
#define PROTA_SHOOTING_FRAMES 10

void protaLogicInit(int i);

void protaLogicUpdate(int i);

void protaKillLogic(int i);

void protaUpdateScenesLogic(int i);

void protaUpdateScenesLogicCore(int i);

void protaPlayerControl(int i);
void changeWeapon();
unsigned char checkIfProtaCanShoot();
#endif
