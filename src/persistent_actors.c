#include "persistent_actors.h"
#include "actors.h"
#include "glmain.h"
#include "logic/iteml.h"
#include "map.h"
#include "video.h"
#include <stdio.h>

void processPersistentActors(unsigned char masterMapX, unsigned char masterMapY,
                             unsigned char *destStart) {
  unsigned char persistentActor;
  unsigned short persistentActorX;
  unsigned char actorId;

  persistentActorX = (destStart - backgroundMap) + (160 - 64);
  persistentActor = mapItems[getMasterMapXYOffset(masterMapX, masterMapY)];
  if (persistentActor == 0) {
    return;
  }

  persistentActor--;
  switch (persistentActor) {
  case ITEMTYPE_BAZOOKA:
  case ITEMTYPE_GUN:
  case ITEMTYPE_MACHINEGUN:
  case ITEMTYPE_SHOTGUN:
  case ITEMTYPE_AIDKIT:
  case ITEMTYPE_PURSE:
  case ITEMTYPE_ARMOR:
  case ITEMTYPE_PLUNGER:
    actorId = addActor(ACTOR_ITEM_ID, persistentActorX, ACTOR_Y + 18,
                       persistentActor);
    break;
  case 8: // neat chair
    actorId = addActor(ACTOR_CHAIR_ID, persistentActorX, ACTOR_Y, 0);
    break;
  case 9: // neat tv
    actorId = addActor(ACTOR_TELE_ID, persistentActorX, ACTOR_Y, 0);
    break;
  case 10: // neat table
    actorId = addActor(ACTOR_TABLE_ID, persistentActorX, ACTOR_Y, 0);
    break;
  case 11: // broken chair
    actorId = addActor(ACTOR_CHAIR_ID, persistentActorX, ACTOR_Y, 0);
    actorList[actorId].Status = 1; // broken chair
    break;
  case 12: // broken tv
    actorId = addActor(ACTOR_TELE_ID, persistentActorX, ACTOR_Y, 0);
    actorList[actorId].Status = 1; // broken chair
    break;
  case 13: // broken table
    actorId = addActor(ACTOR_TABLE_ID, persistentActorX, ACTOR_Y, 0);
    actorList[actorId].Status = 1; // broken chair
    break;
  case 15: // 15+1 neat semiboss
    actorId = addActor(ACTOR_BOSS0_ID, persistentActorX, ACTOR_Y, 0);
    break;

  // TODO: remove on production. This is just for debugging
  default:
    printf("default\n");
    printf("persistentActorX=%u persistentActor=%u masterMapX=%u masterMapY=%u lookAtDirection=%u\n", persistentActorX,
           persistentActor, masterMapX, masterMapY, lookAtDirection);
    getchar();
  }
  actorList[actorId].actorMapX = masterMapX;
  actorList[actorId].actorMapY = masterMapY;
}

