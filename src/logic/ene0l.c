#include "ene0l.h"
#include "../actors.h"
#include "../main.h"
#include <stdlib.h>

#define ENE0_SPEED 0x0100

void enemy0LogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  if (actorList[i].Direction==ACTOR_RIGHT) {
    actorList[i].SpriteId = ENEMY0_RUN_RIGHT_0;
    actorSetSpeedX(i, ENE0_SPEED+ (rand() % 0x80));
  } else {
    actorList[i].SpriteId = ENEMY0_RUN_LEFT_0;
    actorSetSpeedX(i, -ENE0_SPEED-(rand() % 0x80));
  }
}

void enemy0LogicUpdate(int i) {
  if (checkIfActorIsAboutToLeaveStreet(i)==1){
    turnActorDirection(i);
    enemy0UpdateScenesLogicCore(i);
  }
}

void enemy0KillLogic(int i) {}

void enemy0UpdateScenesLogic(int i) {
  // 3 scenes per side
  if ((ticks & 0x07) == 0) {
    enemy0UpdateScenesLogicCore(i);
  }
}


void enemy0UpdateScenesLogicCore(int i) {
    unsigned char snumber;
    snumber = actorList[i].SpriteId + 1;
    if (actorList[i].Direction == ACTOR_RIGHT) {
      if (snumber > ENEMY0_RUN_RIGHT_2 || snumber<ENEMY0_RUN_RIGHT_0) {
        snumber = ENEMY0_RUN_RIGHT_0;
      }
    } else {
      if (snumber > ENEMY0_RUN_LEFT_2 || snumber<ENEMY0_RUN_LEFT_0) {
        snumber = ENEMY0_RUN_LEFT_0;
      }
    }
    actorList[i].SpriteId = snumber;    
}
