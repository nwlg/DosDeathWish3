#include "ene0l.h"
#include "protal.h"
#include "polil.h"
#include "doctorl.h"
#include "../glmain.h"
#include "../actors.h"
#include "../main.h"
#include "../sound.h"
#include "../targeting.h"
#include <stdlib.h>

void poliLogicInit(int i)
{
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter2 = COUNTER_DESINTEGRATION_BODY;
  actorList[i].Status = STATUS_POLI_RUNNING;
  actorList[i].Counter0 = 2;

  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    actorList[i].SpriteId = POLI_RUNNING_RIGHT_0;
    actorSetSpeedX(i, POLI_SPEED + (rand() % 0x80));
  }
  else
  {
    actorList[i].SpriteId = POLI_RUNNING_LEFT_0;
    actorSetSpeedX(i, -POLI_SPEED - (rand() % 0x80));
  }
}

void poliLogicUpdate(int i)
{
  unsigned char index;

  if (checkIfActorIsAboutToLeaveStreet(i) == 1)
  {
    turnActorDirection(i);
    if (actorList[i].Status != STATUS_POLI_ATTENDING)
    {
      poliUpdateScenesLogicCore(i);
    }
    else
    {
      actorList[i].Id = 0;
      // actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
      //                             ? POLI_DYING_RIGHT_2
      //                             : POLI_DYING_LEFT_2;
    }
  }

  actorList[i].Counter0--;

  switch (actorList[i].Status)
    {
    case STATUS_POLI_RUNNING:
      if (actorList[i].Counter0 == 1)
      {
        actorList[i].Counter0 = 2; 
      }    
      if ((rand() % 300 < 2 && actorList[i].Counter0 == 2) && (actorList[i].IndexAtActorsSortByStreetX != 0))
      {
        actorList[i].Status = STATUS_POLI_SHOOTING_0;
        actorList[i].Counter0 = POLI_SHOOTING_FRAMES * 4;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_SHOTTING_RIGHT_0 : POLI_SHOTTING_LEFT_0;
        actorList[i].Moving = 0;
      }
      break;
    case STATUS_POLI_SHOOTING_0:
      if (actorList[i].Counter0 == 0)
      {
        actorList[i].Status = STATUS_POLI_SHOOTING_1;
        actorList[i].Counter0 = POLI_SHOOTING_FRAMES * 2;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_SHOTTING_RIGHT_1 : POLI_SHOTTING_LEFT_1;
        playSample(SFX_VESTHIT);
        index = getNextHittableActorIndex(i);
        if (index != 255) 
        {
          if (actorList[index].Life != 0)
          {
            actorList[index].Status = actorList[index].IAmHitStatus;
            actorList[index].Counter1 = ACTOR_POLI_ID; // to know who hit, useful for prota hurt logic
          }
        }
      }
      break;
    case STATUS_POLI_SHOOTING_1:
      if (actorList[i].Counter0 == 0)
      {
        actorList[i].Status = STATUS_POLI_SHOOTING_2;
        actorList[i].Counter0 = POLI_SHOOTING_FRAMES * 2;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_SHOTTING_RIGHT_2 : POLI_SHOTTING_LEFT_2;
      }
      break;
    case STATUS_POLI_SHOOTING_2:
      if (actorList[i].Counter0 == 0)
      {
        actorList[i].Status = STATUS_POLI_RUN_AGAIN;
        actorList[i].Counter0 = POLI_SHOOTING_FRAMES * 2;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_RUNNING_RIGHT_0 : POLI_RUNNING_LEFT_0;
      }
      break;
    case STATUS_POLI_RUN_AGAIN:
      actorList[i].Moving = 1;
      actorList[i].Status = STATUS_POLI_RUNNING;
      actorList[i].Counter0 = POLI_SHOOTING_FRAMES * 4;
      break;
    case STATUS_POLI_HURT_0:
      actorList[i].Moving = 0;
      actorList[i].Status = STATUS_POLI_HURT_1;
      actorList[i].Counter0 = POLI_HURT_FRAMES * 2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_DYING_RIGHT_0 : POLI_DYING_LEFT_0;
      break;

  // +1 hurt_start
  case STATUS_POLI_EXPLODE:
    addActor(ACTOR_EXPLOSION_ID, actorList[i].X.Xbytes.X, actorList[i].Y.Ybytes.Y, actorList[i].Direction);
    actorList[i].Id = 0;
    break;

  case STATUS_POLI_HURT_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_POLI_HURT_2;
      actorList[i].Counter0 = POLI_HURT_FRAMES * 2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_DYING_RIGHT_1 : POLI_DYING_LEFT_1;
      // machine gun?
      if (currentSelectedWeapon == WEAPON_MACHINEGUN && checkIfActorIsAboutToLeaveStreetOffset(i, 8) != 1)
      {
        actorList[i].Moving = 1; // allow movement
        actorList[i].SpeedX.SpeedXWord = actorList[protaActorIndex].Direction == ACTOR_RIGHT ? POLI_SPEED + (rand() % 4) : -POLI_SPEED - (rand() % 4);
      }
      else
      {
        actorList[i].Moving = 0; // stop moving
      }
    }
    break;

  case STATUS_POLI_HURT_2:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_POLI_DEAD;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_DYING_RIGHT_2 : POLI_DYING_LEFT_2;
    }
    break;


  case STATUS_POLI_DESINTEGRATION_BODY_1:
    actorList[i].Counter2 --;
    if(actorList[i].Counter2 == 0){
       actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_DYING_RIGHT_4 : POLI_DYING_LEFT_4;
       actorList[i].Status = STATUS_POLI_DESINTEGRATION_BODY_2;
       actorList[i].Counter2 = COUNTER_INIT_DESINTEGRATION_BODY;
      }
    break;

    case STATUS_POLI_DESINTEGRATION_BODY_2:
    actorList[i].Counter2 --;
    if(actorList[i].Counter2 == 0){
        actorList[i].Id = 0;
    }
    break;
  
  case STATUS_POLI_DEAD:
    actorList[i].Life = 0;
    actorList[i].Moving = 0; 
    actorList[i].Counter2 --;
    if(actorList[i].Counter2 == 0){
      actorList[i].Status = STATUS_POLI_DESINTEGRATION_BODY_1;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? POLI_DYING_RIGHT_3 : POLI_DYING_LEFT_3;
      actorList[i].CaughtByDoctor = DOCTOR_PATIENT_DEINTEGRATING;
      actorList[i].Counter2 = COUNTER_INIT_DESINTEGRATION_BODY;
    }
    break;

  case STATUS_POLI_ATTENDING:
    break;
  }
}

void poliKillLogic(int i) {}

void poliUpdateScenesLogic(int i)
{
  if (actorList[i].Status == STATUS_POLI_RUNNING)
  {
    // 6 scenes per side
    if ((ticks & 0x07) == 0)
    {
      poliUpdateScenesLogicCore(i);
    }
  }
}

void poliUpdateScenesLogicCore(int i)
{
  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    if (snumber > POLI_RUNNING_RIGHT_5 || snumber < POLI_RUNNING_RIGHT_0)
    {
      snumber = POLI_RUNNING_RIGHT_0;
    }
  }
  else
  {
    if (snumber > POLI_RUNNING_LEFT_5 || snumber < POLI_RUNNING_LEFT_0)
    {
      snumber = POLI_RUNNING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
