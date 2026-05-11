#include "telel.h"
#include "actor_logic_utils.h"
#include "../actors.h"
#include "../glmain.h"

void teleLogicInit(int i) {

  actorList[i].Status = STATUS_TELE_NEW;
  actorList[i].SpriteId = TELE_NEW_0;
  actorList[i].Y.Ybytes.Y = ACTOR_Y - 8+3;
}

void teleLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_TELE_NEW:

    break;

  case STATUS_TELE_BROKEN:

    markBreakableActorBroken(i, TELE_BROKEN_0, 13);
    break;

  case STATUS_TELE_BROKEN_BAZOOKA:
    markBreakableActorBrokenByBazooka(i, STATUS_TELE_BROKEN, 13);
    break;
  }
}

void teleKillLogic(int i) {}

void teleUpdateScenesLogic(int i) {}
