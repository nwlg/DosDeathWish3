#include "ene1l.h"
#include "../actors.h"
#include "../main.h"

#define ENE1_MAX_STEPS 149
#define ENE1_SPEED 0x0100

void enemy1LogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = ACTOR_RIGHT;
  actorList[i].Counter0 = ENE1_MAX_STEPS;
  actorSetSpeedX(i, ENE1_SPEED+actorList[i].Parameter0 );
}

void enemy1LogicUpdate(int i) {
  actorList[i].Counter0--;
  if (actorList[i].Counter0 == 0) {
    // Reset
    actorList[i].Counter0 = ENE1_MAX_STEPS;
    if (actorList[i].Direction == ACTOR_RIGHT) {
      actorList[i].Direction = ACTOR_LEFT;
      actorSetSpeedX(i, -ENE1_SPEED-actorList[i].Parameter0);
    } else {
      actorList[i].Direction = ACTOR_RIGHT;
      actorSetSpeedX(i, ENE1_SPEED+actorList[i].Parameter0);
    }
    enemy1UpdateScenesLogicCore(i);//refresh sprite inmediatly
  }
}

void enemy1KillLogic(int i) {}

void enemy1UpdateScenesLogic(int i) {
  // 6 scenes per side
  if ((ticks & 0x07) == 0) {
    enemy1UpdateScenesLogicCore(i);
  }
}


void enemy1UpdateScenesLogicCore(int i) {
    unsigned char snumber;
    snumber = actorList[i].SpriteId + 1;
    if (actorList[i].Direction == ACTOR_RIGHT) {
      if (snumber > ENEMY1_WALKING_RIGHT_5 || snumber<ENEMY1_WALKING_RIGHT_0) {
        snumber = ENEMY1_WALKING_RIGHT_0;
      }
    } else {
      if (snumber > ENEMY1_WALKING_LEFT_5 || snumber<ENEMY1_WALKING_LEFT_0) {
        snumber = ENEMY1_WALKING_LEFT_0;
      }
    }
    actorList[i].SpriteId = snumber;    
}
