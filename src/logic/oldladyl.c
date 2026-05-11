#include "oldladyl.h"
#include "doctorl.h"
#include "../actors.h"
#include "../main.h"
#include "ene2l.h"
#include "../glmain.h"
#include "../gslgame.h"
#include <stdio.h>
#include <stdlib.h>

// Counter1 will store current DIRECTION even when oldlady faces a different direction whilst is been attacked

void oldladyLogicInit(int i)
{
  actorList[i].Moving = 1;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter1 = actorList[i].Direction;
  actorList[i].Status = STATUS_OLDLADY_WALKING;
  actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
  actorList[i].Counter2 = rand() % 5;
  actorList[i].Counter3 = COUNTER_DESINTEGRATION_BODY;

  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    actorList[i].SpriteId = OLDLADY_WALKING_RIGHT_0;
    actorSetSpeedX(i, OLDLADY_SPEED + (rand() % 0x10));
  }
  else
  {
    actorList[i].SpriteId = OLDLADY_WALKING_LEFT_0;
    actorSetSpeedX(i, -OLDLADY_SPEED - (rand() % 0x10));
  }
}

void oldladyLogicUpdate(int i)
{

  unsigned char actorIndex;

  if (checkIfActorIsAboutToLeaveStreet(i) == 1)
  {
    turnActorDirection(i);
    if (actorList[i].Status != STATUS_OLDLADY_ATTENDING)
    {
      oldladyUpdateScenesLogicCore(i);
    }
    else
    {
      actorList[i].Id = 0;
      // actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
      //                             ? OLDLADY_DYING_RIGHT_1
      //                             : OLDLADY_DYING_LEFT_1;
    }

    actorList[i].Counter1 = actorList[i].Direction;
  }

  switch (actorList[i].Status)
  {
  case STATUS_OLDLADY_WALKING:
    // nothing here at the moment // on her way to 4pm mass service
    break;

  case STATUS_OLDLADY_SWINGING_LOOP_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_SWINGING_LOOP_1;
      actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_1
                                  : OLDLADY_HITTING_LEFT_1;
    }
    break;

  case STATUS_OLDLADY_SWINGING_LOOP_1:
    actorList[i].Counter0--;
    actorIndex = actorList[i].Parameter0;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_FAITH_START;
      actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
      actorList[actorIndex].Status = STATUS_ENE2_HITTING_0;
      actorList[actorIndex].Moving = 0;
      actorList[i].Counter2--;
    }
    break;

  case STATUS_OLDLADY_HURT_START:
    actorList[i].Moving = 0;
    actorList[i].Status = STATUS_OLDLADY_HURT_0;
    actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
    actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                ? OLDLADY_HITTING_RIGHT_0
                                : OLDLADY_HITTING_LEFT_0;
    break;

  case STATUS_OLDLADY_EXPLODE:
    addActor(ACTOR_EXPLOSION_ID, actorList[i].X.Xbytes.X, actorList[i].Y.Ybytes.Y, actorList[i].Direction);
    actorList[i].Id = 0;
    break;

  case STATUS_OLDLADY_HURT_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_HURT_1;
      actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_1
                                  : OLDLADY_HITTING_LEFT_1;
      // machine gun?
      if (currentSelectedWeapon == WEAPON_MACHINEGUN &&
          checkIfActorIsAboutToLeaveStreetOffset(i, 8) != 1)
      {
        actorList[i].Moving = 1; // allow movement
        actorList[i].SpeedX.SpeedXWord =
            actorList[protaActorIndex].Direction == ACTOR_RIGHT
                ? OLDLADY_SPEED + (rand() % 4)
                : -OLDLADY_SPEED - (rand() % 4);
      }
      else
      {
        actorList[i].Moving = 0; // stop moving
      }
    }
    break;

  case STATUS_OLDLADY_HURT_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_HURT_2;
      actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_DYING_RIGHT_0
                                  : OLDLADY_DYING_LEFT_0;
    }
    break;

  case STATUS_OLDLADY_HURT_2:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_HURT_3;
      actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_DYING_RIGHT_1
                                  : OLDLADY_DYING_LEFT_1;
    }
    break;

  case STATUS_OLDLADY_HURT_3:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_DEATH;
    }
    break;

  case STATUS_OLDLADY_FAITH_START:
    actorList[i].Moving = 0;
    actorIndex = actorList[i].Parameter0; // this is the actual agressor index at actorList
    if (actorList[i].Counter2 != 0 && actorList[actorIndex].Id == ACTOR_ENEMY2_ID)
    {
      actorList[i].Status = STATUS_OLDLADY_SWINGING_LOOP_0;
      actorList[i].Counter0 = OLDLADY_HURT_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_0
                                  : OLDLADY_HITTING_LEFT_0;
    }
    else
    {
      actorList[i].Status = STATUS_OLDLADY_FAITH_0;
      actorList[i].Counter0 = OLDLADY_FAITH_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_0
                                  : OLDLADY_HITTING_LEFT_0;
    }
    // actorList[i].Counter1 = actorList[i].Direction; // Previous direction is stored
    actorList[i].Direction = (actorList[actorIndex].Direction + 1) & 0x01; // BEAWARE OF THIS!!! 0 or 1 !!!
    break;

  case STATUS_OLDLADY_FAITH_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_FAITH_1;
      actorList[i].Counter0 = OLDLADY_FAITH_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_1
                                  : OLDLADY_HITTING_LEFT_1;
    }
    break;

  case STATUS_OLDLADY_FAITH_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_FAITH_2;
      actorList[i].Counter0 = OLDLADY_FAITH_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_2
                                  : OLDLADY_HITTING_LEFT_2;
    }

    break;
  case STATUS_OLDLADY_FAITH_2:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_FAITH_3;
      actorList[i].Counter0 = OLDLADY_FAITH_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_3
                                  : OLDLADY_HITTING_LEFT_3;
    }
    break;

  case STATUS_OLDLADY_FAITH_3:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)
    {
      actorList[i].Status = STATUS_OLDLADY_FAITH_4;
      actorList[i].Counter0 = OLDLADY_FAITH_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? OLDLADY_HITTING_RIGHT_4
                                  : OLDLADY_HITTING_LEFT_4;
    }
    break;

  case STATUS_OLDLADY_FAITH_4:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0)                  
    {
      actorIndex = actorList[i].Parameter0; // this is the actual agressor index at actorList
      if (actorList[actorIndex].Id == ACTOR_ENEMY2_ID && (rand() % 2) == 0)
      {
        actorList[actorIndex].Status = actorList[actorIndex].IAmHitStatus;
        actorList[i].Status = STATUS_OLDLADY_WALKING;
        actorList[i].Moving = 1;
        // Restore original direction
        actorList[i].Direction = actorList[i].Counter1;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? OLDLADY_WALKING_RIGHT_0
                                    : OLDLADY_WALKING_LEFT_0;
      }
      else
      {
        actorList[i].Status = STATUS_OLDLADY_HURT_0;
        actorList[i].Counter0 = OLDLADY_HURT_FRAMES * 2;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? OLDLADY_DYING_RIGHT_0
                                    : OLDLADY_DYING_LEFT_0;
      }
    }
    break;

  case STATUS_OLDLADY_DESINTEGRATION_BODY_1:
    actorList[i].Counter3 --;
    if(actorList[i].Counter3 == 0){
       actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? OLDLADY_DYING_RIGHT_3 : OLDLADY_DYING_LEFT_3;
       actorList[i].Status = STATUS_OLDLADY_DESINTEGRATION_BODY_2;
       actorList[i].Counter3 = COUNTER_INIT_DESINTEGRATION_BODY;
      }
    break;

    case STATUS_OLDLADY_DESINTEGRATION_BODY_2:
    actorList[i].Counter3 --;
    if(actorList[i].Counter3 == 0){
        actorList[i].Id = 0;
    }       
    break;

  case STATUS_OLDLADY_DEATH:
    actorList[i].Moving = 0;
    actorList[i].Life = 0;
    actorList[i].Counter3 --;
    if(actorList[i].Counter3 == 0){
      actorList[i].Status = STATUS_OLDLADY_DESINTEGRATION_BODY_1;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ? OLDLADY_DYING_RIGHT_2 : OLDLADY_DYING_LEFT_2;
      actorList[i].CaughtByDoctor = DOCTOR_PATIENT_DEINTEGRATING;
      actorList[i].Counter3 = COUNTER_INIT_DESINTEGRATION_BODY;
    }
    break;

  case STATUS_OLDLADY_ATTENDING:
    break;
  }
}

void oldladyKillLogic(int i) {}

void oldladyUpdateScenesLogic(int i)
{

  if (actorList[i].Status == STATUS_OLDLADY_WALKING)
  {
    // 4 scenes per side
    if ((ticks & 0x0F) == 0)
    {
      oldladyUpdateScenesLogicCore(i);
    }
  }
}

void oldladyUpdateScenesLogicCore(int i)
{

  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;
  if (actorList[i].Direction == ACTOR_RIGHT)
  {
    if (snumber > OLDLADY_WALKING_RIGHT_3 ||
        snumber < OLDLADY_WALKING_RIGHT_0)
    {
      snumber = OLDLADY_WALKING_RIGHT_0;
    }
  }
  else
  {
    if (snumber > OLDLADY_WALKING_LEFT_3 || snumber < OLDLADY_WALKING_LEFT_0)
    {
      snumber = OLDLADY_WALKING_LEFT_0;
    }
  }
  actorList[i].SpriteId = snumber;
}
