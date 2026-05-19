#include "spawn.h"
#include "actors.h"
#include "glmain.h"
#include "gslgame.h"
#include "main.h"
#include "printer.h"
#include "video.h"
#include "logic/doctorl.h"
#include <stdlib.h>

#define EMPTY_SCREEN_FORCE_SPAWN_TICKS 140
#define DEFAULT_SPAWN_ROLL_LIMIT 2
#define POLICE_RETALIATION_SPAWN_ROLL_LIMIT 7
#define POLICE_RETALIATION_VISIBLE_SPAWN_LIMIT 10

static unsigned short emptyScreenTicks;

static unsigned char areCopsHuntingProta() {
  return hittableActorsByActor[COPS_KILL_PROTA_LOCATION] == ACTOR_PROTA_ID;
}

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

static unsigned char selectHostileSpawnActor() {
  switch (rand() % 3) {
  case 0:
    return ACTOR_ENEMY0_ID;
  case 1:
    return ACTOR_ENEMY1_ID;
  }
  return ACTOR_ENEMY2_ID;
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

static unsigned char selectPoliceRetaliationSpawnActor() {
  if ((rand() % 100) < 40) {
    return ACTOR_POLI_ID;
  }

  return selectPeacefulSpawnActor();
}

static unsigned char getHostileSpawnPercent() {
  switch (bossesKilledAtTheMoment) {
  case 0:
    return 50;
  case 1:
    return 60;
  case 2:
    return 70;
  case 3:
    return 80;
  case 4:
    return 88;
  }
  return 90;
}

static unsigned char selectDifficultySpawnActor() {
  if (bossesKilledAtTheMoment == 0) {
    return (rand() % 6) + ACTOR_ENEMY0_ID;
  }

  if ((rand() % 100) < getHostileSpawnPercent()) {
    return selectHostileSpawnActor();
  }

  return selectPeacefulSpawnActor();
}

static unsigned char selectSpawnActor() {
  if (gameOverFlag == 0 && areCopsHuntingProta() != 0) {
    return selectPoliceRetaliationSpawnActor();
  }

  if (peacefulSpawnTicks > 0) {
    return selectPeacefulSpawnActor();
  }

  if (gameOverFlag == 0 && innocentsKilled > MAX_INNOCENTS_KILLED) {
    return selectPeacefulSpawnActor();
  }

  return selectDifficultySpawnActor();
}

static void notifyCopSpawnedIfTrustMessagePending(unsigned char actorId) {
  if (actorId == ACTOR_POLI_ID && copsTrustMessagePending != 0) {
    writeOnPrinterArea("COPS TRUST ON   YOU    AGAIN");
    copsTrustMessagePending = 0;
    copsTrustMessageTicks = 0;
  }
}

static unsigned char addSpawnedActor(unsigned char actorIdToSpawn,
                                     unsigned char direction) {
  if (direction == ACTOR_LEFT) {
    if (currentMapPivot < streetEndPixels - 160 - 32 - 32) {
      if (addActor(actorIdToSpawn, currentMapPivot + 320, ACTOR_Y,
                   direction) == 0) {
        updateMasterMapLocationXYAndProtaWorldXY(0);
      }
      notifyCopSpawnedIfTrustMessagePending(actorIdToSpawn);
      return 1;
    }
  } else {
    if (currentMapPivot > 64) {
      if (addActor(actorIdToSpawn, currentMapPivot - 0, ACTOR_Y,
                   direction) == 0) {
        updateMasterMapLocationXYAndProtaWorldXY(0);
      }
      notifyCopSpawnedIfTrustMessagePending(actorIdToSpawn);
      return 1;
    }
  }

  return 0;
}

void spawnActors(unsigned char alwaysSpawn) {
  unsigned char direction, actorIdToSpawn;
  unsigned char visibleActorsWithoutProta;
  unsigned char forceActivitySpawn;
  unsigned char spawnRollLimit;
  unsigned char visibleSpawnLimit;
  unsigned int i;
  //return;
  direction = ACTOR_LEFT + ((ticks >> 1) & 0x01); // 3 or 4
  i = rand() % 200;
  actorIdToSpawn = selectSpawnActor();
  visibleActorsWithoutProta = countVisibleActorsWithoutProta();
  forceActivitySpawn = 0;
  spawnRollLimit = DEFAULT_SPAWN_ROLL_LIMIT;
  visibleSpawnLimit = VISIBLE_RANDOM_SPAWN_LIMIT;

  if (gameOverFlag == 0 && areCopsHuntingProta() != 0) {
    spawnRollLimit = POLICE_RETALIATION_SPAWN_ROLL_LIMIT;
    visibleSpawnLimit = POLICE_RETALIATION_VISIBLE_SPAWN_LIMIT;
  }

  if (peacefulSpawnTicks == 0 && visibleActorsWithoutProta == 0) {
    if (emptyScreenTicks < EMPTY_SCREEN_FORCE_SPAWN_TICKS) {
      emptyScreenTicks++;
    }
    if (emptyScreenTicks >= EMPTY_SCREEN_FORCE_SPAWN_TICKS) {
      forceActivitySpawn = 1;
    }
  } else {
    emptyScreenTicks = 0;
  }

  if ((i < spawnRollLimit || forceActivitySpawn != 0) &&
      visibleActorsWithoutProta < visibleSpawnLimit) {
    if (addSpawnedActor(actorIdToSpawn, direction) != 0) {
      emptyScreenTicks = 0;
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
