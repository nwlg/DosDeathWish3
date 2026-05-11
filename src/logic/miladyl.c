#include "miladyl.h"
#include "../actors.h"
#include "../main.h"
#include "../glmain.h"
#include "../gslgame.h"
#include "../spawn.h"
#include <stdio.h>
#include <stdlib.h>

void miladyLogicInit(int i) {
  actorList[i].Counter3 = MILADY_TIME_BE_REMOVED;
  actorList[i].Counter2 = (rand() % (5 * 60)) + 2; // 0 to 5 seconds
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  // actorList[i].Counter0 = MILADY_INIT_RAISE_SKIRT;
  actorList[i].Status = STATUS_MILADY_WALKING;
  actorList[i].Y.Ybytes.Y = ACTOR_Y +2;

  if (actorList[i].Direction == ACTOR_RIGHT) {
    actorList[i].SpriteId = MILADY_WALKING_RIGHT_0;
    actorSetSpeedX(i, MILADY_SPEED + (rand() % 0x80));
  } else {
    actorList[i].SpriteId = MILADY_WALKING_LEFT_0;
    actorSetSpeedX(i, -MILADY_SPEED - (rand() % 0x80));
  }
}

void miladyLogicUpdate(int i) {
  unsigned char z;

  if (checkIfActorIsAboutToLeaveStreet(i) == 1) {
    turnActorDirection(i);
    miladyUpdateScenesLogicCore(i);
  }

  actorList[i].Counter2--;

  if (gameOverFlag==1){   // if game over is active
    actorList[i].Counter3--;
    if (actorList[i].Counter3 == 0) {
      // remove myself from the game
      actorList[i].Id = 0;
      spawnActors(1); // spawn another actor right away
      return;
    }
  }     

  switch (actorList[i].Status) {
  case STATUS_MILADY_WALKING:
    if (actorList[i].Counter2 == 0) {
      z = rand() % 10;
      if (z == 0) { // turn around
        turnActorDirection(i);
        miladyUpdateScenesLogicCore(i);
        actorList[i].Counter2 = (rand() % (5 * 60)) + 2; // 0 to 5 seconds
      } else if (z < 7) { // customer luring
        actorList[i].Status = STATUS_MILADY_RAISING_SKIRT_0;
        actorList[i].Counter0 = (rand() % 4) + 1; // 1-4
        actorList[i].Counter2 = MILADY_RAISING_SKIRT;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? MILADY_RAISING_SKIRT_RIGHT_0
                                    : MILADY_RAISING_SKIRT_LEFT_0;
        actorList[i].Moving = 0; // stop
      } else {                   // just stop for a while
        actorList[i].Moving = 0;
        actorList[i].Status = STATUS_MILADY_JUST_WAIT;
        actorList[i].Counter2 = (MILADY_RAISING_SKIRT * 2) + (rand() % 30);
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? MILADY_RAISING_SKIRT_RIGHT_0
                                    : MILADY_RAISING_SKIRT_LEFT_0;
      }
    }
    break;

  case STATUS_MILADY_RAISING_SKIRT_0:
    if (actorList[i].Counter2 == 0) {
      actorList[i].Status = STATUS_MILADY_RAISING_SKIRT_1;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? MILADY_RAISING_SKIRT_RIGHT_1
                                  : MILADY_RAISING_SKIRT_LEFT_1;
      actorList[i].Counter2 = MILADY_RAISING_SKIRT;
    }
    break;

  case STATUS_MILADY_RAISING_SKIRT_1:
    if (actorList[i].Counter2 == 0) {
      actorList[i].Counter0--;
      if (actorList[i].Counter0 == 0) {            // she's moving again
        miladyWalkAgain(i);
      } else { // another luring loop
        actorList[i].Status = STATUS_MILADY_RAISING_SKIRT_0;
        actorList[i].Counter2 = MILADY_RAISING_SKIRT;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? MILADY_RAISING_SKIRT_RIGHT_0
                                    : MILADY_RAISING_SKIRT_LEFT_0;
      }
    }
    break;

  case STATUS_MILADY_JUST_WAIT:
    if (actorList[i].Counter2 == 0) {
      miladyWalkAgain(i);
    }
    break;

  }
}

void miladyWalkAgain(int i)
{
  actorList[i].Counter2 = (rand() % (5 * 60)) + 2; // 0 to 5 seconds
  actorList[i].Status = STATUS_MILADY_WALKING;
  actorList[i].Moving = 1;
  actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                              ? MILADY_WALKING_RIGHT_0
                              : MILADY_WALKING_LEFT_0;
}

void miladyKillLogic(int i) {}

void miladyUpdateScenesLogic(int i) {

  if (actorList[i].Status == STATUS_MILADY_WALKING) {
    // 4 scenes per side
    if ((ticks & 0x07) == 0) {
      miladyUpdateScenesLogicCore(i);
    }
  }
}

void miladyUpdateScenesLogicCore(int i) {

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
  if (actorList[i].Direction == ACTOR_RIGHT) {
    if (snumber > MILADY_WALKING_RIGHT_3 || snumber < MILADY_WALKING_RIGHT_0) {
      snumber = MILADY_WALKING_RIGHT_0;
    }
  } else {
    if (snumber > MILADY_WALKING_LEFT_3 || snumber < MILADY_WALKING_LEFT_0) {
      snumber = MILADY_WALKING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
