#include "exploding.h"
#include "../actors.h"
#include <stdlib.h>

void explodingLogicInit(int i){
  actorList[i].Moving = 0; //TODO: maybe remove
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter0 = EXPLODING_FRAMES*2;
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
      actorList[i].Status=STATUS_EXPLODING_4;
      return;
    }
    actorList[i].SpriteId++;
  }
}

void explodingKillLogic(int i){

}

void explodingUpdateScenesLogic(int i){

}
