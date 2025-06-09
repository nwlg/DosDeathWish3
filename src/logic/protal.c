#include "protal.h"
#include "../actors.h"
#include "../glmain.h"
#include "../main.h"
#include "../sound.h"
#include "../video.h"
#include <stdlib.h>
#include <time.h>


#define PROTA_MAX_STEPS 149
#define PROTA_SPEED 0x0100

void protaLogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorSetSpeedX(i, 0);
}

void protaLogicUpdate(int i) {
  int sampleNumber = 0;
  unsigned char *theBuffer;
  unsigned int theSize;

  if (controllerStatus == SCAN_RIGHT) {
    if (actorList[i].Direction == ACTOR_LEFT ||
        actorList[i].Direction == ACTOR_IDLE) {
      actorList[i].Direction = ACTOR_RIGHT;
      protaUpdateScenesLogicCore(i);
    }
    actorSetSpeedX(i, PROTA_SPEED);
  } else if (controllerStatus == SCAN_LEFT) {
    if (actorList[i].Direction == ACTOR_RIGHT ||
        actorList[i].Direction == ACTOR_IDLE) {
      actorList[i].Direction = ACTOR_LEFT;
      protaUpdateScenesLogicCore(i);
    }
    actorSetSpeedX(i, -PROTA_SPEED);
  } else if (controllerStatus == SCAN_UP &&
             previousControllerStatus != SCAN_UP) { // turn -90
    // destroy any other updateRequests
    updateRequests = 0x04;
    actorSetSpeedX(i, 0);
  } else if (controllerStatus == SCAN_DOWN &&
             previousControllerStatus != SCAN_DOWN) { // turn +90
    // destroy any other updateRequests
    updateRequests = 0x08;
    actorSetSpeedX(i, 0);
  } else if (controllerStatus == SCAN_SPACE &&
             previousControllerStatus != SCAN_SPACE) {
    sampleNumber = sampleNumber + (ticks & 0x01); // 0 or 1
    playSample(sampleNumber);
    // TODO:
    addActor((ticks & 0x01) + ACTOR_ENEMY0_ID, (unsigned short)(currentMapPivot - 10), ACTOR_Y,
             (unsigned char)(rand() % 0x80));
  } else { // stop
    // set right looking at
    if (actorList[i].Direction == ACTOR_RIGHT) {
      actorList[i].SpriteId =
          PROTA_STILL_RIGHT; // next func increases this straight away
    } else if (actorList[i].Direction == ACTOR_LEFT) {
      actorList[i].SpriteId =
          PROTA_STILL_LEFT; // next func increases this straight away
    }
    actorList[i].Direction = ACTOR_IDLE;
    actorSetSpeedX(i, 0);

  }

  /*
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      // Reset
      actorList[i].Counter0 = PROTA_MAX_STEPS;
      if (actorList[i].Direction == ACTOR_RIGHT) {
        actorList[i].Direction = ACTOR_LEFT;
        actorSetSpeedX(i, -PROTA_SPEED-actorList[i].Parameter0);
      } else {
        actorList[i].Direction = ACTOR_RIGHT;
        actorSetSpeedX(i, PROTA_SPEED+actorList[i].Parameter0);
      }
      protaUpdateScenesLogicCore(i);//refresh sprite inmediatly
    }
      */
}

void protaKillLogic(int i) {}

void protaUpdateScenesLogic(int i) {
  // 6 scenes per side
  if ((ticks & 0x07) == 0 && actorList[i].Direction != ACTOR_IDLE) {
    protaUpdateScenesLogicCore(i);
  }
}

void protaUpdateScenesLogicCore(int i) {
  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
  if (actorList[i].Direction == ACTOR_RIGHT) {
    if (snumber > PROTA_RUN_RIGHT_5 || snumber < PROTA_RUN_RIGHT_0) {
      snumber = PROTA_RUN_RIGHT_0;
    }
  } else {
    if (snumber > PROTA_RUN_LEFT_5 || snumber < PROTA_RUN_LEFT_0) {
      snumber = PROTA_RUN_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
