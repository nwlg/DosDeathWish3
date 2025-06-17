#include "oldladyl.h"
#include "../actors.h"
#include "../main.h"

void oldladyLogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Status = STATUS_OLDLADY_WALKING;
  actorList[i].Counter0 = 220;

  if (actorList[i].Direction == ACTOR_RIGHT) {
    actorList[i].SpriteId = OLDLADY_WALKING_LEFT_0;
    actorSetSpeedX(i, OLDLADY_SPEED + (rand() % 0x10));
  } else {
    actorList[i].SpriteId = MILADY_WALKING_LEFT_0;
    actorSetSpeedX(i, -OLDLADY_SPEED - (rand() % 0x10));
  }
}

void oldladyLogicUpdate(int i) {

  if (checkIfActorIsAboutToLeaveStreet(i) == 1) {
    turnActorDirection(i);
    oldladyUpdateScenesLogicCore(i);
  }

  switch (actorList[i].Status) {
    case STATUS_OLDLADY_WALKING:
      if((actorList[i].Counter0 == 0)){
        oldladyUpdateScenesLogicCore(i);
        actorList[i].Counter0 = 200;
      }

    break;
  }
}


void oldladyKillLogic(int i) {}

void oldladyUpdateScenesLogic(int i) {

  if (actorList[i].Status == STATUS_OLDLADY_WALKING) {
    // 4 scenes per side
    if ((ticks & 0x07) == 0) {
      oldladyUpdateScenesLogicCore(i);
    }
  }
}

void oldladyUpdateScenesLogicCore(int i) {

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
  if (actorList[i].Direction == ACTOR_RIGHT) {
    if (snumber > OLDLADY_WALKING_RIGHT_3 || snumber < OLDLADY_WALKING_RIGHT_0) {
      snumber = OLDLADY_WALKING_RIGHT_0;
    }
  } else {
    if (snumber > OLDLADY_WALKING_LEFT_3 || snumber < OLDLADY_WALKING_LEFT_0) {
      snumber = OLDLADY_WALKING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
