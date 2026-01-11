#ifndef FINALBOSS_H
#define FINALBOSS_H


#define STATUS_FINALBOSS_STILL              0
#define STATUS_FINALBOSS_WALKING_RIGHT      1
#define STATUS_FINALBOSS_WALKING_LEFT       2
#define STATUS_FINALBOSS_WALKING_SHOOTING   3
// #define STATUS_FINALBOSS_WALKING_WON        4

#define FINALBOSS_CHANGE_STATUS_MAX_COUNTER  60
#define FINALBOSS_WALKING_FRAME_COUNT        12
#define FINALBOSS_SPEED                      0x0180

void finalbossLogicInit(int i);

void finalbossLogicUpdate(int i);

void finalbossKillLogic(int i);

void finalbossUpdateScenesLogic(int i);



#endif
