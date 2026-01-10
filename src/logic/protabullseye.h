#ifndef PROTABULLSEYE_H
#define PROTABULLSEYE_H


#define STATUS_PROTABULLSEYE_PLAYER_CONTROL    0
#define STATUS_PROTABULLSEYE_SHOOTING_0        1
#define STATUS_PROTABULLSEYE_SHOOTING_1        2

#define PROTABULLSEYE_SHOOTING_RATE    20


#define PROTA_BULLSEYE_SPEED_X 0x0100

void protabullseyeLogicInit(int i);

void protabullseyeLogicUpdate(int i);

void protabullseyeKillLogic(int i);

void protabullseyeUpdateScenesLogic(int i);


#endif
