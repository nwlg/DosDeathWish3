#include "exploding.h"
#include "../actors.h"
#include <stdlib.h>
#include <stdio.h>

void explodingLogicInit(int i){
  actorList[i].Moving = 0; //TODO: maybe remove
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter0 = EXPLODING_FRAMES*2;
  actorList[i].Counter1 = EXPLODING_FRAMES_ASHES;
  actorList[i].Status = STATUS_EXPLODING_0;
  actorList[i].SpriteId = actorList[i].Direction == ACTOR_RIGHT ? ACTOR_EXPLOSION_DYING_RIGHT_0 : ACTOR_EXPLOSION_DYING_LEFT_0;
}

void explodingLogicUpdate(int i){
  actorList[i].Counter0--;
  if (actorList[i].Counter0 == 0) {
    actorList[i].Counter0 = EXPLODING_FRAMES*2;
    actorList[i].Status++;
    if (actorList[i].Status > STATUS_EXPLODING_4) {
      actorList[i].Life = 0; // kill actor
      actorList[i].Status=STATUS_ASHES_EXPLOSION_0;
      actorList[i].SpriteId = actorList[i].Direction == ACTOR_RIGHT ? ACTOR_EXPLOSION_DYING_RIGHT_5 : ACTOR_EXPLOSION_DYING_LEFT_5;
      return;
    }
    actorList[i].SpriteId++;
  }

switch (actorList[i].Status)
{
  case STATUS_ASHES_EXPLOSION_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Counter0 = EXPLODING_FRAMES*4;
      actorList[i].Status=STATUS_ASHES_EXPLOSION_1;
      actorList[i].SpriteId = actorList[i].Direction == ACTOR_RIGHT ? ACTOR_EXPLOSION_DYING_RIGHT_6 : ACTOR_EXPLOSION_DYING_LEFT_6;
    }
    break;

    case STATUS_ASHES_EXPLOSION_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Counter0 = EXPLODING_FRAMES*4;
      actorList[i].Status=STATUS_ASHES_EXPLOSION_2;
      actorList[i].SpriteId = actorList[i].Direction == ACTOR_RIGHT ? ACTOR_EXPLOSION_DYING_RIGHT_4 : ACTOR_EXPLOSION_DYING_LEFT_4;
    }
    break;
    
    case STATUS_ASHES_EXPLOSION_2:
      actorList[i].Counter0--;
      if (actorList[i].Counter1 == 0) {
        actorList[i].Id = 0;

      }else{
          if (actorList[i].Counter0 == 0){
          actorList[i].Counter1--;
          actorList[i].Counter0 = EXPLODING_FRAMES*4;
          actorList[i].Status=STATUS_ASHES_EXPLOSION_0;
          actorList[i].SpriteId = actorList[i].Direction == ACTOR_RIGHT ? ACTOR_EXPLOSION_DYING_RIGHT_5 : ACTOR_EXPLOSION_DYING_LEFT_5;
        }
      }
     
     break;
}

}

void explodingKillLogic(int i){

}

void explodingUpdateScenesLogic(int i){

}
