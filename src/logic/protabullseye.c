#include "protabullseye.h"
#include "../actors.h"
#include "../glmain.h"

// we need to pass actual health in parameter0
void protabullseyeLogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Status = STATUS_PROTABULLSEYE_PLAYER_CONTROL;
  actorList[i].Life = actorList[i].Parameter0; // initial life from parameter0
  actorList[i].Direction = ACTOR_RIGHT; // initial direction
  actorSetSpeedX(i, 0);
}

void protabullseyeLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_PROTABULLSEYE_PLAYER_CONTROL:
    if (controllerStatus == SCAN_RIGHT &&
        actorList[i].X.Xbytes.X <= streetEndPixels + ACTOR_UPPER_STREET_MAX) {
      if (actorList[i].Direction == ACTOR_LEFT) {
        actorList[i].Direction = ACTOR_RIGHT;
      }
      actorSetSpeedX(i, PROTA_BULLSEYE_SPEED_X);
    } else if (controllerStatus == SCAN_LEFT &&
               actorList[i].X.Xbytes.X >= ACTOR_LOWER_STREET_MIN) {
      if (actorList[i].Direction == ACTOR_RIGHT) {
        actorList[i].Direction = ACTOR_LEFT;
      }
      actorSetSpeedX(i, -PROTA_BULLSEYE_SPEED_X);
    } else if (controllerStatus == SCAN_SPACE) {
      actorList[i].Status = STATUS_PROTABULLSEYE_SHOOTING_0;
      //updateAmmunition(-1, currentSelectedWeapon);
    }
    break;

  case STATUS_PROTABULLSEYE_SHOOTING_0:
    actorList[i].Moving = 0; // stop moving
    //actual shot TODO
    actorList[i].Counter0 = PROTABULLSEYE_SHOOTING_RATE;
    actorList[i].Status = STATUS_PROTABULLSEYE_SHOOTING_1;
    break;

  case STATUS_PROTABULLSEYE_SHOOTING_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
        actorList[i].Status = STATUS_PROTABULLSEYE_PLAYER_CONTROL; //recover control
    }
    break;
  } // end switch
}


void protabullseyeKillLogic(int i) {}

void protabullseyeUpdateScenesLogic(int i) {}
