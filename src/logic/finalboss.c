#include "finalboss.h"
#include "../actors.h"
#include "../glmain.h"
#include <stdlib.h>

void finalbossLogicInit(int i) {
  actorList[i].Status = STATUS_FINALBOSS_STILL;
  actorList[i].Moving = 0;
  actorList[i].Counter0 = FINALBOSS_CHANGE_STATUS_MAX_COUNTER;
}

void finalbossLogicUpdate(int i) {

  if (checkIfActorIsAboutToLeaveStreet(i) == 1) {
    turnActorDirection(i);
  }


  if (actorList[i].Counter0 > 0) {
    actorList[i].Counter0--;
    return;
  } else {
    actorList[i].Status = rand() % 4; // 0-3

    switch (actorList[i].Status) {
        case STATUS_FINALBOSS_STILL:
            actorList[i].Counter0 = FINALBOSS_CHANGE_STATUS_MAX_COUNTER / 2;
            actorList[i].Moving = 0;
        break;
        case STATUS_FINALBOSS_WALKING_RIGHT:
            actorList[i].Counter0 = FINALBOSS_CHANGE_STATUS_MAX_COUNTER;
            actorList[i].Counter1 = FINALBOSS_WALKING_FRAME_COUNT;
            actorList[i].Moving = 1;
            actorList[i].SpriteId = FINALBOSS_WALK_0;
            actorList[i].Direction = ACTOR_RIGHT;
            actorSetSpeedX(i, FINALBOSS_SPEED);
        break;
        case STATUS_FINALBOSS_WALKING_LEFT:
            actorList[i].Counter0 = FINALBOSS_CHANGE_STATUS_MAX_COUNTER;
            actorList[i].Counter1 = FINALBOSS_WALKING_FRAME_COUNT;
            actorList[i].Moving = 1;
            actorList[i].SpriteId = FINALBOSS_WALK_0;
            actorList[i].Direction = ACTOR_LEFT;
            actorSetSpeedX(i, -FINALBOSS_SPEED);
        break;
        case STATUS_FINALBOSS_WALKING_SHOOTING:
            actorList[i].Counter0 = FINALBOSS_CHANGE_STATUS_MAX_COUNTER / 2;
            actorList[i].Counter1 = FINALBOSS_WALKING_FRAME_COUNT;
            actorList[i].Moving = 0;
            actorList[i].SpriteId = FINALBOSS_SHOOT_0;
            
            actorList[protaActorIndex].Life += 6;       // Hit prota (bullseye at this very moment) 
            updateRequests = updateRequests | 0x0040; // update injury bar
        break;
        }
  }
}

void finalbossKillLogic(int i) {}

void finalbossUpdateScenesLogic(int i) {

  switch (actorList[i].Status) {
    case STATUS_FINALBOSS_STILL:
        actorList[i].SpriteId = FINALBOSS_WALK_0;
        break;
    case STATUS_FINALBOSS_WALKING_RIGHT:
    case STATUS_FINALBOSS_WALKING_LEFT:
        actorList[i].Counter1--;
        if (actorList[i].Counter1 == 0) {
            actorList[i].Counter1 = FINALBOSS_WALKING_FRAME_COUNT;
            if (actorList[i].SpriteId == FINALBOSS_WALK_0) {
                actorList[i].SpriteId = FINALBOSS_WALK_1;
            } else {
                actorList[i].SpriteId = FINALBOSS_WALK_0;
            }
        }
        break;
    case STATUS_FINALBOSS_WALKING_SHOOTING:
        actorList[i].Counter1--;
        if (actorList[i].Counter1 == 0) {
        actorList[i].Counter1 = FINALBOSS_WALKING_FRAME_COUNT;
            if (actorList[i].SpriteId == FINALBOSS_SHOOT_0) {
                actorList[i].SpriteId = FINALBOSS_WALK_0;
            } else {
                actorList[i].SpriteId = FINALBOSS_SHOOT_0;
            }
        }
        break;
    }
}
