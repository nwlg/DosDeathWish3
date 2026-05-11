#include "ene0l.h"
#include "protal.h"
#include "doctorl.h"
#include "../glmain.h"
#include "../actors.h"
#include "../main.h"
#include "../sound.h"
#include "../targeting.h"
#include <stdlib.h>

void enemy0LogicInit(int i)
{
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter2 = COUNTER_DESINTEGRATION_BODY;
  actorList[i].Counter0 = 2;
  actorList[i].Status = STATUS_ENE0_RUNNING;

  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    actorList[i].SpriteId = ENEMY0_RUN_RIGHT_0;
    actorSetSpeedX(i, ENE0_SPEED + (rand() % 0x80));
  }
  else
  {
    actorList[i].SpriteId = ENEMY0_RUN_LEFT_0;
    actorSetSpeedX(i, -ENE0_SPEED - (rand() % 0x80));
  }
}

void enemy0LogicUpdate(int i)
{
  unsigned char index;

  if (checkIfActorIsAboutToLeaveStreet(i) == 1)
  {
    turnActorDirection(i);
    if (actorList[i].Status != STATUS_ENE0_ATTENDING)
    {
      enemy0UpdateScenesLogicCore(i);
    }
    else
    {
      actorList[i].Id = 0;
      // actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
      //                             ? ENEMY0_DYING_RIGHT_2
      //                             : ENEMY0_DYING_LEFT_2;
    }
  }

  actorList[i].Counter0--;

  switch (actorList[i].Status)
  {
  case STATUS_ENE0_RUNNING:
    if (actorList[i].Counter0 == 1)
    {
      actorList[i].Counter0 = 2; // cooldown time to avoid shooting again for some time DONE!
    }
    if (rand() % 300 < 2 && actorList[i].Counter0 == 2)
    { // TODO: don't use rand
      actorList[i].Status = STATUS_ENE0_BEFORE_SHOOTING;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES * 4;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_SHOOTING_RIGHT_0 : ENEMY0_SHOOTING_LEFT_0;
      actorList[i].Moving = 0;
    }
    break;

  case STATUS_ENE0_BEFORE_SHOOTING:
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_SHOOTING;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES * 2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_SHOOTING_RIGHT_1 : ENEMY0_SHOOTING_LEFT_1;
      // fire your cannons!
      index = getNextHittableActorIndex(i);
      if (index != 255) // found hittable actor
      {
        if (actorList[index].Life != 0)
        {
          actorList[index].Status = actorList[index].IAmHitStatus;
          actorList[index].Counter1 = ACTOR_ENEMY0_ID;
          playSample(SFX_VESTHIT);
        }
      }
    }
    break;

  case STATUS_ENE0_SHOOTING:
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_AFTER_SHOOTING;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES * 4;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_SHOOTING_RIGHT_0 : ENEMY0_SHOOTING_LEFT_0;
    }
    break;

  case STATUS_ENE0_AFTER_SHOOTING:
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_RUNNING;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_RUN_RIGHT_0 : ENEMY0_RUN_LEFT_0;
      actorList[i].Moving = 1;
      actorList[i].Counter0 = ENE0_SHOOTING_FRAMES * 3; // cooldown time to avoid shooting again for some time
    }
    break;

  case STATUS_ENE0_HURT_START:
    actorList[i].Moving = 0;
    actorList[i].Status = STATUS_ENE0_HURT_0;
    actorList[i].Counter0 = ENE0_HURT_FRAMES * 2;
    actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_DYING_RIGHT_0 : ENEMY0_DYING_LEFT_0;
    break;

  // +1 hurt_start
  case STATUS_ENE0_EXPLODE:
    addActor(ACTOR_EXPLOSION_ID, actorList[i].X.Xbytes.X, actorList[i].Y.Ybytes.Y, actorList[i].Direction);
    actorList[i].Id = 0;
    break;

  case STATUS_ENE0_HURT_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_HURT_1;
      actorList[i].Counter0 = ENE0_HURT_FRAMES * 2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_DYING_RIGHT_1 : ENEMY0_DYING_LEFT_1;
      // machine gun?
      if (currentSelectedWeapon == WEAPON_MACHINEGUN && checkIfActorIsAboutToLeaveStreetOffset(i, 8) != 1)
      {
        actorList[i].Moving = 1; // allow movement
        actorList[i].SpeedX.SpeedXWord = actorList[protaActorIndex].Direction == ACTOR_RIGHT ? ENE0_SPEED + (rand() % 4) : -ENE0_SPEED - (rand() % 4);
      }
      else
      {
        actorList[i].Moving = 0; // stop moving
      }
    }
    break;

  case STATUS_ENE0_HURT_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_ENE0_DEAD;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_DYING_RIGHT_2 : ENEMY0_DYING_LEFT_2;
    }
    break;

    case STATUS_ENE0_DESINTEGRATION_BODY_1:
    actorList[i].Counter2 --;
    if(actorList[i].Counter2 == 0){
       actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_DYING_RIGHT_4 : ENEMY0_DYING_LEFT_4;
       actorList[i].Status = STATUS_ENE0_DESINTEGRATION_BODY_2;
       actorList[i].Counter2 = COUNTER_INIT_DESINTEGRATION_BODY;
      }
    break;

    case STATUS_ENE0_DESINTEGRATION_BODY_2:
    actorList[i].Counter2 --;
    if(actorList[i].Counter2 == 0){
        actorList[i].Id = 0;
    }
    break;

  case STATUS_ENE0_DEAD:
    actorList[i].Life = 0;
    actorList[i].Moving = 0; // because of machine gun
    actorList[i].Counter2 --;
    if(actorList[i].Counter2 == 0){
      actorList[i].Status = STATUS_ENE0_DESINTEGRATION_BODY_1;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? ENEMY0_DYING_RIGHT_3 : ENEMY0_DYING_LEFT_3;
      actorList[i].CaughtByDoctor = DOCTOR_PATIENT_DEINTEGRATING;
      actorList[i].Counter2 = COUNTER_INIT_DESINTEGRATION_BODY;
    }
    break;

  case STATUS_ENE0_ATTENDING:
    break;
  }
}

void enemy0KillLogic(int i) {}

void enemy0UpdateScenesLogic(int i)
{
  if (actorList[i].Status == STATUS_ENE0_RUNNING)
  {
    // 3 scenes per side
    if ((ticks & 0x07) == 0)
    {
      enemy0UpdateScenesLogicCore(i);
    }
  }
}

void enemy0UpdateScenesLogicCore(int i)
{
  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    if (snumber > ENEMY0_RUN_RIGHT_2 || snumber < ENEMY0_RUN_RIGHT_0)
    {
      snumber = ENEMY0_RUN_RIGHT_0;
    }
  }
  else
  {
    if (snumber > ENEMY0_RUN_LEFT_2 || snumber < ENEMY0_RUN_LEFT_0)
    {
      snumber = ENEMY0_RUN_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
