#include "miladyl.h"
#include "../actors.h"
#include "../main.h"
#include <stdlib.h>
#include <stdio.h>



void miladyLogicInit(int i){
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter0 = MILADY_INIT_RAISE_SKIRT;
  actorList[i].Status = STATUS_MILADY_WALKING;

  if (actorList[i].Direction==ACTOR_RIGHT) {
    actorList[i].SpriteId = MILADY_WALKING_RIGHT_0;
    actorSetSpeedX(i, MILADY_SPEED + (rand() % 0x80));
  } else {
    actorList[i].SpriteId = MILADY_WALKING_LEFT_0;
    actorSetSpeedX(i, -MILADY_SPEED -(rand() % 0x80));
  }
}

void miladyLogicUpdate(int i){
  int z=0;
  
  if (checkIfActorIsAboutToLeaveStreet(i)==1){
    turnActorDirection(i);
    miladyUpdateScenesLogicCore(i);
  }

  actorList[i].Counter1--;

  switch (actorList[i].Status)
  {
    case STATUS_MILADY_WALKING:
      z=(rand()%4)+1;
      actorList[i].Counter0--;
      if(actorList[i].Counter0 == 0 && z > 2){
         z = (rand() % 4) + 1; 
         actorList[i].Counter0 = z;
         actorList[i].Status = STATUS_MILADY_RAISING_SKIRT_0;
         actorList[i].Counter1 = MILADY_RAISING_SKIRT;  
      }
      break;

    case STATUS_MILADY_RAISING_SKIRT_0:
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? MILADY_RAISING_SKIRT_RIGHT_0 : MILADY_RAISING_SKIRT_LEFT_0;
      actorList[i].Moving = 0;
      if(actorList[i].Counter1 == 0){
          actorList[i].Status = STATUS_MILADY_RAISING_SKIRT_1;
          actorList[i].Counter1 = MILADY_RAISING_SKIRT;
      }  
      break;

      case STATUS_MILADY_RAISING_SKIRT_1:
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? MILADY_RAISING_SKIRT_RIGHT_1 : MILADY_RAISING_SKIRT_LEFT_1;
      if(actorList[i].Counter1 == 0){
         actorList[i].Counter0 --;
        if( actorList[i].Counter0 == 0){
          actorList[i].Counter0 = MILADY_INIT_RAISE_SKIRT;
          actorList[i].Status = STATUS_MILADY_WALKING;
          actorList[i].Moving = 1;
        }else{
          actorList[i].Status = STATUS_MILADY_RAISING_SKIRT_0;
          actorList[i].Counter1 = MILADY_RAISING_SKIRT;
        }
      }
      break;
  }
}


void miladyKillLogic(int i){}


void miladyUpdateScenesLogic(int i){

  if (actorList[i].Status == STATUS_MILADY_WALKING) {
    // 4 scenes per side
    if ((ticks & 0x07) == 0) {
      miladyUpdateScenesLogicCore(i);
    }
  }

}


void miladyUpdateScenesLogicCore(int i){

  unsigned char snumber;
    snumber = actorList[i].SpriteId + 1;
    if (actorList[i].Direction == ACTOR_RIGHT) {
      if (snumber > MILADY_WALKING_RIGHT_3 || snumber<MILADY_WALKING_RIGHT_0) {
        snumber = MILADY_WALKING_RIGHT_0;
      }
    } else {
      if (snumber > MILADY_WALKING_LEFT_3 || snumber<MILADY_WALKING_LEFT_0) {
        snumber = MILADY_WALKING_LEFT_0;
      }
    }
    actorList[i].SpriteId = snumber;  

}
