#include "doctorl.h"
#include "../actors.h"
#include "../main.h"
#include "../gslgame.h"
#include <stdlib.h>
#include <stdio.h>
#include "oldladyl.h"


void doctorLogicInit(int i){

  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Status = STATUS_DOCTOR_RUNNING;

  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    actorList[i].SpriteId = DOCTOR_RUNNING_RIGHT_0;
    actorSetSpeedX(i, DOCTOR_SPEED + (rand() % 0x10));
  }
  else
  {
    actorList[i].SpriteId = DOCTOR_RUNNING_LEFT_0;
    actorSetSpeedX(i, -DOCTOR_SPEED - (rand() % 0x10));
  }

}

void doctorLogicUpdate(int i){

  if (checkIfActorIsAboutToLeaveStreet(i) == 1)
  {
    turnActorDirection(i);
    doctorUpdateScenesLogicCore(i);
  }

  switch (actorList[i].Status)
  {
  case STATUS_DOCTOR_RUNNING:
    //potentiallyCatchable = 255;
    if(actorList[i].X.Xbytes.X == actorList[potentiallyCatchable].X.Xbytes.X){
      actorList[i].Status = STATUS_CATCHING_RUNNING_0;
    }
    break;

  case STATUS_CATCHING_RUNNING_0:
    
    //potentiallyCatchable = 255;
    //actorList[i].CaughtByDoctor = 1;
    actorList[i].Status = STATUS_CATCHING_RUNNING_1;
    if (actorList[i].Direction == ACTOR_RIGHT)
    {
      actorList[i].SpriteId = DOCTOR_CATCHING_DEAD_RIGHT_0;
      actorSetSpeedX(i, -DOCTOR_SPEED + (rand() % 0x10));
      actorList[potentiallyCatchable].Status ++;
      actorSetSpeedX(potentiallyCatchable, -DOCTOR_SPEED + (rand() % 0x10));
    }
    else
    {
      actorList[i].SpriteId = DOCTOR_CATCHING_DEAD_LEFT_0;
      actorSetSpeedX(i, DOCTOR_SPEED - (rand() % 0x10));
      actorList[potentiallyCatchable].Status ++;
      actorSetSpeedX(potentiallyCatchable, DOCTOR_SPEED - (rand() % 0x10));
    }
    break;

  case STATUS_CATCHING_RUNNING_1:
    
    //actorList[potentiallyCatchable].CaughtByDoctor = 1;
    break;

  }
}

void doctorKillLogic(int i){}

void doctorUpdateScenesLogic(int i){

  if (actorList[i].Status == STATUS_DOCTOR_RUNNING)
  {
    // 6 scenes per side
    if ((ticks & 0x07) == 0)
    {
      doctorUpdateScenesLogicCore(i);
    }
  }
  if (actorList[i].Status == STATUS_CATCHING_RUNNING_1)
  {
    // 6 scenes per side
    if ((ticks & 0x07) == 0)
    {
      doctorUpdateScenesLogicCoreCatching(i);
    }
  }
}

void doctorUpdateScenesLogicCore(int i){

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;

  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    if (snumber > DOCTOR_RUNNING_RIGHT_5 || snumber < DOCTOR_RUNNING_RIGHT_0)
    {
      snumber = DOCTOR_RUNNING_RIGHT_0;
    }
  }
  else
  {
    if (snumber > DOCTOR_RUNNING_LEFT_5 || snumber < DOCTOR_RUNNING_LEFT_0)
    {
      snumber = DOCTOR_RUNNING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}

void doctorUpdateScenesLogicCoreCatching(int i){

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
    // printf("Sprite id con snumber: %d", snumber);
    // getchar();

  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    if (snumber > DOCTOR_CATCHING_DEAD_RIGHT_5 || snumber < DOCTOR_CATCHING_DEAD_RIGHT_0)
    {
      snumber = DOCTOR_CATCHING_DEAD_RIGHT_0;
    }
  }
  else
  {
    if (snumber > DOCTOR_CATCHING_DEAD_LEFT_5 || snumber < DOCTOR_CATCHING_DEAD_LEFT_0)
    {
      snumber = DOCTOR_CATCHING_DEAD_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}

