#ifndef PROTAL_H
#define PROTAL_H


#define STATUS_PROTA_PLAYER_CONTROL         0
#define STATUS_PROTA_HURT_START             1
#define STATUS_PROTA_HURT_0                 2
#define STATUS_PROTA_HURT_1                 3


#define PROTA_HURT_FRAMES 10

void protaLogicInit(int i);

void protaLogicUpdate(int i);

void protaKillLogic(int i);

void protaUpdateScenesLogic(int i);

void protaUpdateScenesLogicCore(int i);

void protaPlayerControl(int i);
#endif
