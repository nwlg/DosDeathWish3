#include "chairl.h"
#include "../actors.h"
#include "../map.h"

void chairLogicInit(int i) {

  actorList[i].Status = STATUS_CHAIR_NEW;
  actorList[i].SpriteId = CHAIR_NEW_0;
}

void chairLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_CHAIR_NEW:

    break;

  case STATUS_CHAIR_BROKEN:

    actorList[i].SpriteId = CHAIR_BROKEN_0;
    actorList[i].Life = 0;
    actorList[i].CaughtByDoctor = 1;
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
