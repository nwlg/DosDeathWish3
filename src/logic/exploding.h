#ifndef EXPLODING_H
#define EXPLODING_H


#define STATUS_EXPLODING_0              0
#define STATUS_EXPLODING_1              1
#define STATUS_EXPLODING_2              2
#define STATUS_EXPLODING_3              3
#define STATUS_EXPLODING_4              4
#define STATUS_EXPLODING_5              5 //first ashes scene
#define STATUS_EXPLODING_6              6
#define STATUS_EXPLODING_7              7 //last ashes scene

#define EXPLODING_FRAMES       5
#define EXPLODING_FRAMES_ASHES 3


void explodingLogicInit(int i);

void explodingLogicUpdate(int i);

void explodingKillLogic(int i);

void explodingUpdateScenesLogic(int i);

#endif
