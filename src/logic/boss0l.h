#ifndef BOSS0L_H
#define BOSS0L_H

#define STATUS_BOSS_SITTING                    0
#define STATUS_BOSS_HAS_BEEN_SHOT              1
#define STATUS_BOSS_DYING                      2



void bossLogicInit(int i);

void bossLogicUpdate(int i);

void bossKillLogic(int i);

void bossUpdateScenesLogic(int i);

#endif

