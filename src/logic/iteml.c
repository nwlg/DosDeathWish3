#include "../actors.h"
#include "../glmain.h"
#include "../map.h"

// Parameter0 has the itemType

void itemLogicInit(int i) {
  actorList[i].Moving = 0;
  actorList[i].SpriteId = ITEM_BAZOOKA_0 + actorList[i].Parameter0;
}

void itemLogicUpdate(int i) {
  // check if actor takes you
  if (actorList[protaActorIndex].X.Xbytes.X < actorList[i].X.Xbytes.X + 16 &&
      actorList[protaActorIndex].X.Xbytes.X > actorList[i].X.Xbytes.X - 16) {
    // Collision (sort of ...)
    actorList[i].Id = 0;
    // Apply item effect (more bullets, etc)

    // remove from mapItems
    mapItems[getMasterMapXYOffset(actorList[i].actorMapX,
                                  actorList[i].actorMapY)] = 0;
  }
}

void itemKillLogic(int i) {}

void itemUpdateScenesLogic(int i) {}
