#include "tablel.h"
#include "actor_logic_utils.h"
#include "../actors.h"
#include "../glmain.h"

void tableLogicInit(int i) {

  actorList[i].Status = STATUS_TABLE_NEW;
  actorList[i].SpriteId = TABLE_NEW_0;
  actorList[i].Y.Ybytes.Y = ACTOR_Y -3;
}

void tableLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_TABLE_NEW:

    break;

  case STATUS_TABLE_BROKEN:

    markBreakableActorBroken(i, TABLE_BROKEN_0, 14);
    break;

  case STATUS_TABLE_BROKEN_BAZOOKA:
    markBreakableActorBrokenByBazooka(i, STATUS_TABLE_BROKEN, 14);
    break;
  }
}

void tableKillLogic(int i) {}

void tableUpdateScenesLogic(int i) {}
