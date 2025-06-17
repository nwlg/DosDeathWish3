#ifndef EXPLODING_H
#define EXPLODING_H


#define STATUS_EXPLODING_0         0
#define STATUS_EXPLODING_1         1
#define STATUS_EXPLODING_2         2
#define STATUS_EXPLODING_3         3
#define STATUS_EXPLODING_4         4

#define EXPLODING_FRAMES 5


void explodingLogicInit(int i);

void explodingLogicUpdate(int i);

void explodingKillLogic(int i);

void explodingUpdateScenesLogic(int i);

#endif
