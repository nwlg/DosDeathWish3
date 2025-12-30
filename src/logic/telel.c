#include "telel.h"
#include "doctorl.h"
#include "../actors.h"
#include "../map.h"
#include "../glmain.h"

void teleLogicInit(int i) {

  actorList[i].Status = STATUS_TELE_NEW;
  actorList[i].SpriteId = TELE_NEW_0;
  actorList[i].Y.Ybytes.Y = ACTOR_Y - 8+3;
}

void teleLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_TELE_NEW:

    break;

  case STATUS_TELE_BROKEN:

    actorList[i].SpriteId = TELE_BROKEN_0;
    actorList[i].Life = 0;
    actorList[i].CaughtByDoctor =
        DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED; // We prevent it from being collected by the doctor when destroyed
    mapItems[getMasterMapXYOffset(
        actorList[i].actorMapX, // TODO: create constants for these IDs
        actorList[i].actorMapY)] =
        13; // this id is found at map.c processPersistentActors() +1
    break;

  case STATUS_TELE_BROKEN_BAZOOKA:
    actorList[i].Status = STATUS_TELE_BROKEN;
    mapItems[getMasterMapXYOffset(
        actorList[i].actorMapX, // TODO: create constants for these IDs
        actorList[i].actorMapY)] =
        13; // this id is found at map.c processPersistentActors() +1
    break;
  }
}

void teleKillLogic(int i) {}

void teleUpdateScenesLogic(int i) {}
