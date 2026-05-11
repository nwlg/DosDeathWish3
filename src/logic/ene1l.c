#include "ene1l.h"
#include "../actors.h"
#include "../collision.h"
#include "../glmain.h"
#include "../main.h"
#include "../sound.h"
#include "../targeting.h"
#include "doctorl.h"
#include "oldladyl.h"
#include "protal.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void enemy1LogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter2 = COUNTER_DESINTEGRATION_BODY;
  actorList[i].Status = STATUS_ENE1_WALKING;
  if (actorList[i].Direction == ACTOR_RIGHT) {
    actorList[i].SpriteId = ENEMY1_WALKING_RIGHT_0;
    actorSetSpeedX(i, ENE1_SPEED + (rand() % 0x80));
  } else {
    actorList[i].SpriteId = ENEMY1_WALKING_LEFT_0;
    actorSetSpeedX(i, -ENE1_SPEED - (rand() % 0x80));
  }
}

void enemy1LogicUpdate(int i) {
  unsigned char nextActorIndex;

  if (checkIfActorIsAboutToLeaveStreet(i) == 1) {
    turnActorDirection(i);
    if (actorList[i].Status != STATUS_ENE1_ATTENDING) {
      enemy1UpdateScenesLogicCore(i);
    } else {
      actorList[i].Id = 0;

      // actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
      //                             ? ENEMY1_DYING_RIGHT_2
      //                             : ENEMY1_DYING_LEFT_2;
    }
  }

  actorList[i].Counter0--;

  switch (actorList[i].Status) {
  case STATUS_ENE1_WALKING:
    // Check if collides
    checkIfCollides(i);
    break;

  case STATUS_ENE1_HITTING_0:
    if (actorList[i].Counter0 == 0) {
      actorList[i].Status = STATUS_ENE1_HITTING_1;
      actorList[i].Counter0 = ENE1_HITTING_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_HITTING_RIGHT_1
                                  : ENEMY1_HITTING_LEFT_1;
      // play sound here
      playSample(SFX_CLUBHIT);
      // Make the other actor hurt
      nextActorIndex = actorList[i].Counter1;
      if ((actorList[nextActorIndex].Id == ACTOR_OLDLADY_ID &&
           actorList[nextActorIndex].Life != 0 &&
           actorList[nextActorIndex].Status == GENERIC_BAU_STATUS) ||
          (actorList[nextActorIndex].Id != ACTOR_PROTA_ID &&
           actorList[nextActorIndex].Id != ACTOR_OLDLADY_ID &&
           actorList[nextActorIndex].Life != 0) ||
          (actorList[nextActorIndex].Id == ACTOR_PROTA_ID &&
           (actorList[nextActorIndex].Status == GENERIC_BAU_STATUS ||
            (actorList[nextActorIndex].Status >= STATUS_PROTA_NO_AMMO_0 &&
             actorList[nextActorIndex].Status <= STATUS_PROTA_NO_AMMO_2)))) {
        actorList[nextActorIndex].Status =
            actorList[nextActorIndex].IAmHitStatus;
        actorList[nextActorIndex].Parameter0 = i;
      }
    }
    break;

  case STATUS_ENE1_HITTING_1:
    if (actorList[i].Counter0 == 0) {
      actorList[i].Status = STATUS_ENE1_HITTING_COOLDOWN;
      actorList[i].Counter0 = ENE1_HITTING_FRAMES * 3;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_WALKING_RIGHT_1
                                  : ENEMY1_WALKING_LEFT_1;
      ; // stand by
    }
    break;

  case STATUS_ENE1_HITTING_COOLDOWN:
    if (actorList[i].Counter0 == 0) {
      if (checkIfCollides(i) == 0) { // 0 not colliding , 1 it is colliding
        // carry on walking. Direction was already set
        actorList[i].Status = STATUS_ENE1_WALKING;
        actorList[i].Counter0 = ENE1_MAX_STEPS;
        actorList[i].Moving = 1; // enable movement
      }
    }
    break;

  case STATUS_ENE1_HURT_START:
    actorList[i].Moving = 0;
    actorList[i].Status = STATUS_ENE1_HURT_0;
    actorList[i].Counter0 = ENE1_HURT_FRAMES * 2;
    actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                ? ENEMY1_DYING_RIGHT_0
                                : ENEMY1_DYING_LEFT_0;
    break;
  // +1 hurt_start
  case STATUS_ENE1_EXPLODE:
    addActor(ACTOR_EXPLOSION_ID, actorList[i].X.Xbytes.X,
             actorList[i].Y.Ybytes.Y, actorList[i].Direction);
    actorList[i].Id = 0;
    break;

  case STATUS_ENE1_HURT_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Status = STATUS_ENE1_HURT_1;
      actorList[i].Counter0 = ENE1_HURT_FRAMES * 2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_DYING_RIGHT_1
                                  : ENEMY1_DYING_LEFT_1;
      // machine gun?
      if (currentSelectedWeapon == WEAPON_MACHINEGUN &&
          checkIfActorIsAboutToLeaveStreetOffset(i, 8) != 1) {
        actorList[i].Moving = 1; // allow movement
        actorList[i].SpeedX.SpeedXWord =
            actorList[protaActorIndex].Direction == ACTOR_RIGHT
                ? ENE1_SPEED + (rand() % 4)
                : -ENE1_SPEED - (rand() % 4);
      } else {
        actorList[i].Moving = 0; // stop moving
      }
    }
    break;

  case STATUS_ENE1_HURT_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Status = STATUS_ENE1_DEAD;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_DYING_RIGHT_2
                                  : ENEMY1_DYING_LEFT_2;
    }
    break;

  case STATUS_ENE1_DESINTEGRATION_BODY_1:
    actorList[i].Counter2--;
    if (actorList[i].Counter2 == 0) {
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_DYING_RIGHT_4
                                  : ENEMY1_DYING_LEFT_4;
      actorList[i].Status = STATUS_ENE1_DESINTEGRATION_BODY_2;
      actorList[i].Counter2 = COUNTER_INIT_DESINTEGRATION_BODY;
    }
    break;

  case STATUS_ENE1_DESINTEGRATION_BODY_2:
    actorList[i].Counter2--;
    if (actorList[i].Counter2 == 0) {
      actorList[i].Id = 0;
    }
    break;

  case STATUS_ENE1_DEAD:
    actorList[i].Life = 0;
    actorList[i].Moving = 0; // stop moving because of machine gun
    actorList[i].Counter2--;
    if (actorList[i].Counter2 == 0) {
      actorList[i].Status = STATUS_ENE1_DESINTEGRATION_BODY_1;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_DYING_RIGHT_3
                                  : ENEMY1_DYING_LEFT_3;
      actorList[i].CaughtByDoctor = DOCTOR_PATIENT_DEINTEGRATING;
      actorList[i].Counter2 = COUNTER_INIT_DESINTEGRATION_BODY;
    }
    break;

  case STATUS_ENE1_ATTENDING:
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
    if (snumber > ENEMY1_WALKING_RIGHT_5 || snumber < ENEMY1_WALKING_RIGHT_0) {
      snumber = ENEMY1_WALKING_RIGHT_0;
    }
  } else {
    if (snumber > ENEMY1_WALKING_LEFT_5 || snumber < ENEMY1_WALKING_LEFT_0) {
      snumber = ENEMY1_WALKING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}

unsigned char checkIfCollides(int i) {
  unsigned char nextActorIndex;
  unsigned char randomNumber;

  nextActorIndex = getNextHittableActorIndex(i);
  if (nextActorIndex != 255) // found hittable actor
  {
    randomNumber = rand() % 100;
    if ((actorList[nextActorIndex].Id == ACTOR_ENEMY0_ID ||
         actorList[nextActorIndex].Id == ACTOR_OLDLADY_ID ||
         actorList[nextActorIndex].Id == ACTOR_POLI_ID) &&
        (randomNumber > 3) &&
        actorList[nextActorIndex].Status == GENERIC_BAU_STATUS) {
      return 0; // do not always hit these actors when crossing paths
    }
    if (actorList[nextActorIndex].Life != 0 &&
        getActorsDistanceAbs(i, nextActorIndex) < 20) {
      actorList[i].Counter1 = nextActorIndex; // Use later. Write the index of
                                              // the other actor for later

      actorList[i].Status = STATUS_ENE1_HITTING_0;
      actorList[i].Counter0 = ENE1_HITTING_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? ENEMY1_HITTING_RIGHT_0
                                  : ENEMY1_HITTING_LEFT_0;
      actorList[i].Moving = 0; // stop moving
      return 1;
    }
  }
  return 0;
}
