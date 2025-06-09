#include "ene1l.h"
#include "../actors.h"
#include "../main.h"
#include "../collisio.h"

void enemy1LogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = ACTOR_RIGHT;
  actorList[i].Status = STATUS_ENE1_WALKING;
  actorList[i].Counter0 = ENE1_MAX_STEPS;
  actorSetSpeedX(i, ENE1_SPEED+actorList[i].Parameter0 );
}

void enemy1LogicUpdate(int i) {

  actorList[i].Counter0--;
  
  switch (actorList[i].Status)
  {
  case STATUS_ENE1_WALKING:
    if (actorList[i].Counter0==0){
      actorList[i].Id=0; // kill actor
    }

    // Check if collides
    checkIfCollides(i);
    break;
  
  case STATUS_ENE1_HITTING_0:
    if (actorList[i].Counter0 == 0) {
          actorList[i].Status = STATUS_ENE1_HITTING_1;
          actorList[i].Counter0 = ENE1_HITTING_FRAMES;
          actorList[i].SpriteId = ENEMY1_HITTING_RIGHT_1;
          //Maybe play sound here
          //Make the other actor get hurt
    }
    break;

  case STATUS_ENE1_HITTING_1:
    if (actorList[i].Counter0 == 0) {
          actorList[i].Status = STATUS_ENE1_HITTING_COOLDOWN;
          actorList[i].Counter0 = ENE1_HITTING_FRAMES*3;
          actorList[i].SpriteId = ENEMY1_WALKING_RIGHT_1; //stand by
    }
    break;


  case STATUS_ENE1_HITTING_COOLDOWN:
    if (actorList[i].Counter0 == 0) {
        if (checkIfCollides(i)==0){ //0 not colliding , 1 it is colliding
          // carry on walking
          actorList[i].Direction = ACTOR_RIGHT;
          actorList[i].Status = STATUS_ENE1_WALKING;
          actorList[i].Counter0 = ENE1_MAX_STEPS;
          actorList[i].Moving = 1; // enable movement
        }
    }
    break;
  }

}

void enemy1KillLogic(int i) {}

void enemy1UpdateScenesLogic(int i) {
  if (actorList[i].Status == STATUS_ENE1_WALKING) {
  // 6 scenes per side
    if ((ticks & 0x07) == 0) {
      enemy1UpdateScenesLogicCore(i);
    }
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


unsigned char checkIfCollides(int i){
    unsigned char nextActorIndex;
      //Always right direction for this test
    nextActorIndex = actorsSortByStreetX[actorList[i].IndexAtActorsSortByStreetX + 1];
    if (nextActorIndex != 255){
      //there is another actor in the right
      //check type
      if (actorList[nextActorIndex].Id == ACTOR_PROTA_ID) {
        // Actor hittable, let's check distance
        if (getActorsDistanceAbs(i,nextActorIndex)< 20){
          actorList[i].Status = STATUS_ENE1_HITTING_0;
          actorList[i].Counter0 = ENE1_HITTING_FRAMES;
          actorList[i].SpriteId = ENEMY1_HITTING_RIGHT_0;
          actorList[i].Moving = 0; // stop moving
          return 1;
        }
      } 
    }
  return 0;
}
