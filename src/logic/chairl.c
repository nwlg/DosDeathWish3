#include "chairl.h"
#include "doctorl.h"
#include "../actors.h"
#include "../map.h"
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

    actorList[i].SpriteId = CHAIR_BROKEN_0;
    actorList[i].Life = 0;
    actorList[i].CaughtByDoctor = DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED;
    // update from mapItems
    mapItems[getMasterMapXYOffset(
        actorList[i].actorMapX, // TODO: create constants for these IDs
        actorList[i].actorMapY)] =
        12; // this id is found at map.c processPersistentActors() +1
    break;

  case STATUS_CHAIR_BROKEN_BAZOOKA:
    actorList[i].Status = STATUS_CHAIR_BROKEN;
    mapItems[getMasterMapXYOffset(actorList[i].actorMapX,
                                  actorList[i].actorMapY)] =
        12; // this id is found at map.c processPersistentActors() +1
    break;
  }
}

void chairKillLogic(int i) {}

void chairUpdateScenesLogic(int i) {}
