#include "finalboss.h"
#include "protabullseye.h"
#include "../actors.h"
#include "../glmain.h"
#include "../gslgame.h"
#include "../video.h"
#include <stdlib.h>

void finalbossLogicInit(int i) {
  actorList[i].Status = STATUS_FINALBOSS_STILL;
  actorList[i].Moving = 0;
  actorList[i].Counter0 = FINALBOSS_CHANGE_STATUS_MAX_COUNTER;
}

void finalbossLogicUpdate(int i) {

//   if (gameOverFlag == 1) {
//     actorList[i].Moving = 0; 
//     actorList[i].SpriteId = FINALBOSS_WALK_0; 
//     return; // do nothing if game over
//   }

  if (checkIfActorIsAboutToLeaveStreet(i) == 1) {
    turnActorDirection(i);
  }


    if (actorList[protaActorIndex].Status >= STATUS_PROTABULLSEYE_DYING_0 &&
        actorList[protaActorIndex].Status <= STATUS_PROTABULLSEYE_DYING_2) {
        actorList[i].Moving = 0;
        actorList[i].SpriteId = FINALBOSS_WALK_0;
        return;
    }

    if (actorList[protaActorIndex].Life > 100) {
        actorList[i].Moving = 0;                            // stop final boss
        //actorList[i].Status = STATUS_FINALBOSS_WALKING_WON;
                                 // GAME OVER begins
        actorList[protaActorIndex].Status = STATUS_PROTABULLSEYE_DYING_0;   // prota notified of death
        actorList[protaActorIndex].Moving = 0;
        actorList[protaActorIndex].Counter1 = 120; // counter to next dying scene
    //        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
    //                            ? PROTA_DYING_RIGHT_0 
    //                            : PROTA_DYING_LEFT_0;
        writeOnPrinterArea("    GAME OVER");
        return;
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
            if (drawBulletImpact()==1) {
                actorList[protaActorIndex].Life += 10;
            } else {
                actorList[protaActorIndex].Life+=6; // just a scratch
            }
//          actorList[protaActorIndex].Life += 6;       // Hit prota (bullseye at this very moment) 
            updateRequests = updateRequests | 0x0040; // update injury bar
        break;
        // case STATUS_FINALBOSS_WALKING_WON:

        // break;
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
