#include "spawn.h"
#include "actors.h"
#include "glmain.h"
#include "gslgame.h"
#include "main.h"
#include "printer.h"
#include "video.h"
#include "logic/doctorl.h"
#include <stdlib.h>

static unsigned char countVisibleActorsWithoutProta() {
  unsigned char count;
  unsigned char i;

  count = 0;
  for (i = 0; i < MAX_NUMBER_ACTORS; i++) {
    if (actorList[i].Id != 0 && (actorList[i].StatusFlags & 0x01) != 0 &&
        actorList[i].Id != ACTOR_PROTA_ID &&
        actorList[i].Id != ACTOR_PROTA_BULLSEYE_ID) {
      count++;
    }
  }
  return count;
}

static unsigned char selectPeacefulSpawnActor() {
  switch (rand() % 3) {
  case 0:
    return ACTOR_POLI_ID;
  case 1:
    return ACTOR_MILADY_ID;
  }
  return ACTOR_OLDLADY_ID;
}

static unsigned char selectReducedPolicePeacefulSpawnActor() {
  if ((rand() % 6) == 0) {
    return ACTOR_POLI_ID;
  }
  if ((rand() & 0x01) == 0) {
    return ACTOR_MILADY_ID;
  }
  return ACTOR_OLDLADY_ID;
}

static unsigned char selectReducedPoliceSpawnActor() {
  switch (rand() % 12) {
  case 0:
    return ACTOR_POLI_ID;
  case 1:
  case 2:
    return ACTOR_ENEMY0_ID;
  case 3:
  case 4:
    return ACTOR_ENEMY1_ID;
  case 5:
  case 6:
    return ACTOR_ENEMY2_ID;
  case 7:
  case 8:
    return ACTOR_MILADY_ID;
  }
  return ACTOR_OLDLADY_ID;
}

static unsigned char selectSpawnActor() {
  if (peacefulSpawnTicks > 0) {
    return selectPeacefulSpawnActor();
  }

  if (gameOverFlag == 0 && innocentsKilled > MAX_INNOCENTS_KILLED) {
    if (bossesKilledAtTheMoment >= 5) {
      return selectReducedPolicePeacefulSpawnActor();
    }
    return selectPeacefulSpawnActor();
  }

  if (bossesKilledAtTheMoment >= 5) {
    return selectReducedPoliceSpawnActor();
  }

  return (rand() % 6) + ACTOR_ENEMY0_ID;
}

static void notifyCopSpawnedIfTrustMessagePending(unsigned char actorId) {
  if (actorId == ACTOR_POLI_ID && copsTrustMessagePending != 0) {
    writeOnPrinterArea("COPS TRUST ON   YOU    AGAIN");
    copsTrustMessagePending = 0;
    copsTrustMessageTicks = 0;
  }
}

void spawnActors(unsigned char alwaysSpawn) {
  unsigned char direction, actorIdToSpawn;
  unsigned int i;
  //return;
  direction = ACTOR_LEFT + ((ticks >> 1) & 0x01); // 3 or 4
  i = rand() % 200;
  actorIdToSpawn = selectSpawnActor();

  if (i < 2 &&
      countVisibleActorsWithoutProta() < VISIBLE_RANDOM_SPAWN_LIMIT) {
    if (direction == ACTOR_LEFT) {
      if (currentMapPivot < streetEndPixels - 160 - 32 - 32) {
        if (addActor(actorIdToSpawn, currentMapPivot + 320, ACTOR_Y,
                 direction)==0){
                  updateMasterMapLocationXYAndProtaWorldXY(0);
                 }
        notifyCopSpawnedIfTrustMessagePending(actorIdToSpawn);
      }
    } else {
      if (currentMapPivot > 64) {
        if (addActor(actorIdToSpawn, currentMapPivot - 0, ACTOR_Y,
                 direction)==0){
                  updateMasterMapLocationXYAndProtaWorldXY(0);
                 }
        notifyCopSpawnedIfTrustMessagePending(actorIdToSpawn);
      }
    }
  }

  if (alwaysSpawn==0){  // this flag controls if we always spawn or we do it randomly
    if ((rand() % 300)>2){
      return;
    }
  }

  // spawn doctors?
  if (potentiallyCatchable != 255 &&
      actorList[potentiallyCatchable].CaughtByDoctor == DOCTOR_PATIENT_AVAILABLE_TO_BE_SAVED) {
    if ((direction == ACTOR_LEFT) &&
        (currentMapPivot < streetEndPixels - 160 - 32 - 32)) {
      if (addActor(ACTOR_DOCTOR_ID, currentMapPivot + 320, ACTOR_Y, direction)==0){ // if prota or demo main actor, update protaWorldX/Y
         updateMasterMapLocationXYAndProtaWorldXY(0);
      }
    } else if ((direction == ACTOR_RIGHT) && (currentMapPivot > 64)) {
      if (addActor(ACTOR_DOCTOR_ID, currentMapPivot - 0, ACTOR_Y, direction)==0){ // if prota or demo main actor, update protaWorldX/Y
         updateMasterMapLocationXYAndProtaWorldXY(0);
      }
    }
  }
}
