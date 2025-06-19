#ifndef OLDLADYL_H
#define OLDLADYL_H


#define STATUS_OLDLADY_WALKING           0


#define OLDLADY_SPEED 0x0070


void oldladyLogicInit(int i);

void oldladyLogicUpdate(int i);

void oldladyKillLogic(int i);

void oldladyUpdateScenesLogic(int i);

void oldladyUpdateScenesLogicCore(int i);

#endif
