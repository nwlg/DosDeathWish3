#ifndef CHAIRL_H
#define CHAIRL_H

#define STATUS_CHAIR_NEW                    0
#define STATUS_CHAIR_BROKEN                 1
#define STATUS_CHAIR_BROKEN_BAZOOKA         2



void chairLogicInit(int i);

void chairLogicUpdate(int i);

void chairKillLogic(int i);

void chairUpdateScenesLogic(int i);

#endif


