#ifndef TELE_H
#define TELE_H

#define STATUS_TELE_NEW                   0
#define STATUS_TELE_BROKEN                1
#define STATUS_TELE_BROKEN_BAZOOKA        2

void teleLogicInit(int i);

void teleLogicUpdate(int i);

void teleKillLogic(int i);

void teleUpdateScenesLogic(int i);

#endif

