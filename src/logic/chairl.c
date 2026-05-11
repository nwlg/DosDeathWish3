#include "chairl.h"
#include "actor_logic_utils.h"
#include "../actors.h"
#include "../glmain.h"

void chairLogicInit(int i) {

  actorList[i].Status = STATUS_CHAIR_NEW;
  actorList[i].SpriteId = CHAIR_NEW_0;
  actorList[i].Y.Ybytes.Y = ACTOR_Y - 8+3+2;
}

void chairLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_CHAIR_NEW:

    break;

  case STATUS_CHAIR_BROKEN:

    markBreakableActorBroken(i, CHAIR_BROKEN_0, 12);
    break;

  case STATUS_CHAIR_BROKEN_BAZOOKA:
    markBreakableActorBrokenByBazooka(i, STATUS_CHAIR_BROKEN, 12);
    break;
  }
}

void chairKillLogic(int i) {}

void chairUpdateScenesLogic(int i) {}
