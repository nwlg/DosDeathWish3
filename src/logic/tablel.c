#include "tablel.h"
#include "../actors.h"
#include "../map.h"
#include "doctorl.h"
#include "../glmain.h"

void tableLogicInit(int i) {

  actorList[i].Status = STATUS_TABLE_NEW;
  actorList[i].SpriteId = TABLE_NEW_0;
  actorList[i].Y.Ybytes.Y = ACTOR_Y -3;
}

void tableLogicUpdate(int i) {

  switch (actorList[i].Status) {
  case STATUS_TABLE_NEW:

    break;

  case STATUS_TABLE_BROKEN:

    actorList[i].SpriteId = TABLE_BROKEN_0;
    actorList[i].Life = 0;
    actorList[i].CaughtByDoctor =
        DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED; // We prevent it from being collected by the doctor when destroyed
    mapItems[getMasterMapXYOffset(
        actorList[i].actorMapX, // TODO: create constants for these IDs
        actorList[i].actorMapY)] =
        14; // this id is found at map.c processPersistentActors() +1
    break;

  case STATUS_TABLE_BROKEN_BAZOOKA:
    actorList[i].Status = STATUS_TABLE_BROKEN;
    mapItems[getMasterMapXYOffset(
        actorList[i].actorMapX, // TODO: create constants for these IDs
        actorList[i].actorMapY)] =
        14; // this id is found at map.c processPersistentActors() +1
    break;
  }
}

void tableKillLogic(int i) {}

void tableUpdateScenesLogic(int i) {}
