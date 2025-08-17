#include "doctorl.h"
#include "../actors.h"
#include "../collision.h"
#include "../glmain.h"
#include "../main.h"
#include "oldladyl.h"
#include <stdio.h>
#include <stdlib.h>

// Counter1 will keep track fixed potentiallyCatchable . Every frame
// potentiallyCatchable changes its value, so Counter1 won't do it.
void doctorLogicInit(int i) {

  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Status = STATUS_DOCTOR_RUNNING;
  actorList[i].Counter1 = potentiallyCatchable;
  actorList[potentiallyCatchable].CaughtByDoctor =
      DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED; // This one is taken!!!

  if (actorList[i].Direction == ACTOR_RIGHT) {
    actorList[i].SpriteId = DOCTOR_RUNNING_RIGHT_0;
    actorSetSpeedX(i, DOCTOR_SPEED + (rand() % 0x10));
  } else {
    actorList[i].SpriteId = DOCTOR_RUNNING_LEFT_0;
    actorSetSpeedX(i, -DOCTOR_SPEED - (rand() % 0x10));
  }
}

void doctorLogicUpdate(int i) {

  if (checkIfActorIsAboutToLeaveStreet(i) == 1) {
    actorList[i].Id = 0;
    // turnActorDirection(i);
    // doctorUpdateScenesLogicCore(i);
  }

  switch (actorList[i].Status) {
  case STATUS_DOCTOR_RUNNING:
    // First keep checking if actor to be rescued is still active!!
    if ((actorList[actorList[i].Counter1].Id != 0) 
        && (actorList[actorList[i].Counter1].CaughtByDoctor == DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED) 
        && (actorList[actorList[i].Counter1].Life ==
         0)) // Is the actor potentiallyCatchable is still available?
    {
      actorList[actorList[i].Counter1].Counter2 =
          COUNTER_DESINTEGRATION_BODY+50; // Extra time so that the body doesn't
                                       // disintigrate during the course of
                                       // piking it up
      // let's check if the actor to be rescued is close enough to be rescued
      if (getActorsDistanceAbs(i, actorList[i].Counter1) <
          DOCTOR_CATCHING_DISTANCE) {
        actorList[i].Status = STATUS_CATCHING_RUNNING_0;
        actorList[actorList[i].Counter1]
            .Status++; // actor being rescued jumps to next status, and them
                       // will be on that status until being exited from screen
                       // edge
        actorList[actorList[i].Counter1].Moving = 1; // move
        if (actorList[i].Direction == ACTOR_RIGHT) {
          actorSetSpeedX(actorList[i].Counter1, -DOCTOR_SPEED);
          actorSetSpeedX(i, -DOCTOR_SPEED);
        } else {
          actorSetSpeedX(actorList[i].Counter1, DOCTOR_SPEED);
          actorSetSpeedX(i, DOCTOR_SPEED);
        }
      }
    }

    break;

  case STATUS_CATCHING_RUNNING_0:

    break;
  }
}

void doctorKillLogic(int i) {}

void doctorUpdateScenesLogic(int i) {

  if (actorList[i].Status == STATUS_DOCTOR_RUNNING) {
    // 6 scenes per side
    if ((ticks & 0x07) == 0) {
      doctorUpdateScenesLogicCore(i);
    }
  }
  if (actorList[i].Status == STATUS_CATCHING_RUNNING_0) {
    // 6 scenes per side
    if ((ticks & 0x07) == 0) {
      doctorUpdateScenesLogicCoreCatching(i);
    }
  }
}

void doctorUpdateScenesLogicCore(int i) {

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;

  if (actorList[i].Direction == ACTOR_RIGHT) {
    if (snumber > DOCTOR_RUNNING_RIGHT_5 || snumber < DOCTOR_RUNNING_RIGHT_0) {
      snumber = DOCTOR_RUNNING_RIGHT_0;
    }
  } else {
    if (snumber > DOCTOR_RUNNING_LEFT_5 || snumber < DOCTOR_RUNNING_LEFT_0) {
      snumber = DOCTOR_RUNNING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}

void doctorUpdateScenesLogicCoreCatching(int i) {

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;

  if (actorList[i].Direction == ACTOR_RIGHT) {
    if (snumber > DOCTOR_CATCHING_DEAD_RIGHT_5 ||
        snumber < DOCTOR_CATCHING_DEAD_RIGHT_0) {
      snumber = DOCTOR_CATCHING_DEAD_RIGHT_0;
    }
  } else {
    if (snumber > DOCTOR_CATCHING_DEAD_LEFT_5 ||
        snumber < DOCTOR_CATCHING_DEAD_LEFT_0) {
      snumber = DOCTOR_CATCHING_DEAD_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
