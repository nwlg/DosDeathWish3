#include "ene0l.h"
#include "protal.h"
#include "../actors.h"
#include "../main.h"
#include <stdlib.h>


void enemy0LogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter0 = 2;
  actorList[i].Status = STATUS_ENE0_RUNNING;

  if (actorList[i].Direction==ACTOR_RIGHT) {
    actorList[i].SpriteId = ENEMY0_RUN_RIGHT_0;
    actorSetSpeedX(i, ENE0_SPEED+ (rand() % 0x80));
  } else {
    actorList[i].SpriteId = ENEMY0_RUN_LEFT_0;
    actorSetSpeedX(i, -ENE0_SPEED-(rand() % 0x80));
  }
}

void enemy0LogicUpdate(int i) {
  unsigned char index;

  if (checkIfActorIsAboutToLeaveStreet(i)==1){
    turnActorDirection(i);
    enemy0UpdateScenesLogicCore(i);
  }

  actorList[i].Counter0--;

  switch (actorList[i].Status)
  {
  case STATUS_ENE0_RUNNING:
    if (actorList[i].Counter0==1){
      actorList[i].Counter0=2;    //cooldown time to avoid shooting again for some time DONE!
    }
    if (rand()%300<2 && actorList[i].Counter0==2){ //TODO: don't use rand
      actorList[i].Status = STATUS_ENE0_BEFORE_SHOOTING;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES*4;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_SHOOTING_RIGHT_0 : ENEMY0_SHOOTING_LEFT_0;
      actorList[i].Moving = 0;
    }
    break;

  case STATUS_ENE0_BEFORE_SHOOTING:
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_SHOOTING;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES*2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_SHOOTING_RIGHT_1 : ENEMY0_SHOOTING_LEFT_1;
      // TODO: fire your cannons!
      index = getNextHittableActorIndex(i);
      if (index != 255) // found hittable actor
      {
        if (actorList[index].Id==ACTOR_PROTA_ID){
          actorList[index].Status = STATUS_PROTA_HURT_START;
        }
      }
    }
    break;

  case STATUS_ENE0_SHOOTING:
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_AFTER_SHOOTING;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES*4;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_SHOOTING_RIGHT_0 : ENEMY0_SHOOTING_LEFT_0;
    }
    break;

  case STATUS_ENE0_AFTER_SHOOTING:
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_RUNNING;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_RUN_RIGHT_0 : ENEMY0_RUN_LEFT_0;   
      actorList[i].Moving = 1;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES*3; //cooldown time to avoid shooting again for some time
    }
    break;
  }
}

void enemy0KillLogic(int i) {}

void enemy0UpdateScenesLogic(int i) {
  if (actorList[i].Status == STATUS_ENE0_RUNNING) {
  // 3 scenes per side
    if ((ticks & 0x07) == 0) {
      enemy0UpdateScenesLogicCore(i);
    }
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
