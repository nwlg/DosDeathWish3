#include "boss0l.h"
#include "../actors.h"
#include "../hud.h"
#include "../map.h"
#include "../glmain.h"
#include "../printer.h"
#include "ene2l.h"
#include "tablel.h"

void bossLogicInit(int i)
{
  actorList[i].Status = STATUS_BOSS_SITTING;
  actorList[i].SpriteId = BOSS_SITTING_0;
  actorList[i].Counter1 = 0;
}

void bossLogicUpdate(int i)
{
  unsigned char bossTableIndex;
  unsigned char bossIndex;
  unsigned char *printerMessage;

  switch (actorList[i].Status)
  {
  case STATUS_BOSS_SITTING:

    if (actorList[i].Counter1 == 1)
    {
      actorList[i].SpriteId = BOSS_IS_BEEN_SHOT_0;
    }
    break;

  case STATUS_BOSS_HAS_BEEN_SHOT:
    actorList[i].Counter1++;
    actorList[i].SpriteId = BOSS_IS_BEEN_SHOT_0;
    if (actorList[i].Counter1 == 2)
    {
      actorList[i].Status = STATUS_BOSS_DYING;
    }
    else
    {
      actorList[i].Status = STATUS_BOSS_SITTING;
    }
    break;

  case STATUS_BOSS_DYING:
    bossTableIndex = addActor(ACTOR_TABLE_ID, actorList[i].X.Xbytes.X,
                              actorList[i].Y.Ybytes.Y, actorList[i].Direction);
    actorList[bossTableIndex].Status = STATUS_TABLE_BROKEN;
    mapItems[getMasterMapXYOffset(
        actorList[i].actorMapX, // TODO: create constants for these IDs
        actorList[i].actorMapY)] =
        14; // this id is found at map.c processPersistentActors() +1
    bossIndex = addActor(ACTOR_ENEMY2_ID, actorList[i].X.Xbytes.X,
                         actorList[i].Y.Ybytes.Y, actorList[i].Direction);
    actorList[bossIndex].SpriteId = ENEMY2_DYING_RIGHT_2;
    actorList[bossIndex].Status = STATUS_ENE2_DEAD;
    actorList[bossIndex].Direction = ACTOR_RIGHT;
    actorList[i].Id = 0;
    bossesKilledAtTheMoment++;
    peacefulSpawnTicks = SEMIBOSS_PEACEFUL_SPAWN_TICKS;
    if (hittableActorsByActor[COPS_KILL_PROTA_LOCATION] == ACTOR_PROTA_ID) {
      copsTrustMessagePending = 1;
      copsTrustMessageTicks = COPS_TRUST_MESSAGE_TICKS;
    }
    innocentsKilled = 0;
    hittableActorsByActor[COPS_KILL_PROTA_LOCATION] = ACTOR_ENEMY0_ID;

    printerMessage = 0;
    if (actorList[i].actorMapX == 11 && actorList[i].actorMapY == 9) {
      printerMessage = "CENTRAL AREA    FREED";
    } else if (actorList[i].actorMapX == 5 && actorList[i].actorMapY == 2) {
      printerMessage = "NORTH WEST AREA FREED";
    } else if (actorList[i].actorMapX == 8 && actorList[i].actorMapY == 14) {
      printerMessage = "SOUTH WEST AREA FREED";
    } else if (actorList[i].actorMapX == 18 && actorList[i].actorMapY == 14) {
      printerMessage = "SOUTH EAST AREA FREED";
    } else if (actorList[i].actorMapX == 18 && actorList[i].actorMapY == 2) {
      printerMessage = "NORTH EAST AREA FREED";
    }

    if (bossesKilledAtTheMoment == 5) {
      writeOnPrinterArea("KILL MANNY FRAKER  YOU WILL FIND HIM AT VERY    NORTH EAST");
    } else {
      writeOnPrinterArea("BOSS KILLED     RIOT IS UNDER   CONTROL");
      if (printerMessage != 0) {
        writeOnPrinterArea(printerMessage);
      }
    }
    updateBossesFaces();
    cleanItemOrBossFromFullMiniMapBitmapItemsAndPersistentActors(i); // clean
                                                                      // from
                                                                      // fullMiniMapBitmapItemsAndPersistentActors
    break;
  }
}

void bossKillLogic(int i) {}

void bossUpdateScenesLogic(int i) {}
