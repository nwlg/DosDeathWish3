#include "protal.h"
#include "../actors.h"
#include "../collision.h"
#include "../glmain.h"
#include "../main.h"
#include "../map.h"
#include "../sound.h"
#include "../video.h"
#include "../gslgame.h"
#include "../glmain.h"
#include <stdlib.h>
#include <time.h>


#define PROTA_MAX_STEPS 149
#define PROTA_SPEED 0x0100

void protaLogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Status = STATUS_PROTA_PLAYER_CONTROL;
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter1 = 0;  //used to control who has been shot
  actorList[i].Life = 1;
  actorSetSpeedX(i, 0);
}

// protaPlayerControl

void protaLogicUpdate(int i) {
  unsigned char index, indexNext;
  unsigned char tmpWeapon;

  switch (actorList[i].Status) {
  case STATUS_PROTA_PLAYER_CONTROL:
            protaPlayerControl(i);  //BAU
            break;

/*
    switch (actorList[i].SubStatus) {
        case 0:
            protaPlayerControl(i);  //BAU
            break;

        case SUBSTATUS_PROTA_NO_AMMO_0:
          actorList[i].Counter0--;
          if (actorList[i].Counter0 == 0) {
            actorList[i].Status = SUBSTATUS_PROTA_NO_AMMO_1;
            actorList[i].Counter0 = 30;
            actorList[i].SpriteId = PROTA_OUTOFAMMO_1;
          }
          break;
        
        case SUBSTATUS_PROTA_NO_AMMO_1:
          actorList[i].Counter0--;
          if (actorList[i].Counter0 == 0) {
            actorList[i].Status = SUBSTATUS_PROTA_NO_AMMO_2;
            actorList[i].Counter0 = 20;
            actorList[i].SpriteId = PROTA_OUTOFAMMO_0;
          }
          break;

        case SUBSTATUS_PROTA_NO_AMMO_2:
          actorList[i].Counter0--;
          if (actorList[i].Counter0 == 0) {
            actorList[i].Moving = 1; // allow movement
            actorList[i].SpeedX.SpeedXWord = 0x0000;
            actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                        ? PROTA_STILL_RIGHT
                                        : PROTA_STILL_LEFT;
            actorList[i].SubStatus = 0; // back to normal BAU
            actorList[i].Status = STATUS_PROTA_PLAYER_CONTROL; // JUST in case , probably not needed
          }
          break;
    }
    break;
    */
  case STATUS_PROTA_HURT_START:
    if(actorList[i].Counter1 == ACTOR_ENEMY0_ID){
      if (drawBulletImpact()==1) {
        actorList[i].Life += 6;
      } else {
         actorList[i].Life+=2; // just a scratch
      }
    } else {
      actorList[i].Life += 3;
    }
    updateRequests = updateRequests | 0x0040; // update injury bar

    // if life>100 then player start to die!!!
    if (actorList[i].Life > 100) {
      gameOverFlag = 1; // GAME OVER begins
      actorList[i].Status = STATUS_PROTA_DYING_0;
      actorList[i].Moving = 0;
      actorList[i].Counter1 = 20; // counter to next dying scene
          actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                ? PROTA_DYING_RIGHT_0
                                : PROTA_DYING_LEFT_0;
      writeOnPrinterArea("    GAME OVER");
      return;

    }

    actorList[i].Counter1 = 0;
    actorList[i].Moving = 0;
    actorList[i].Status = STATUS_PROTA_HURT_0;
    actorList[i].Counter0 = PROTA_HURT_FRAMES;
    actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                ? PROTA_HURT_RIGHT_0
                                : PROTA_HURT_LEFT_0;
    break;

  case STATUS_PROTA_HURT_0:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Status = STATUS_PROTA_HURT_1;
      actorList[i].Counter0 = PROTA_HURT_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? PROTA_HURT_RIGHT_1
                                  : PROTA_HURT_LEFT_1;
    }
    break;

  case STATUS_PROTA_HURT_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Moving = 1;
      actorList[i].Status = STATUS_PROTA_PLAYER_CONTROL;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? PROTA_RUN_RIGHT_0
                                  : PROTA_RUN_LEFT_0;
    }
    break;


  case STATUS_PROTA_DYING_0:
    actorList[i].Counter1--;
    if (actorList[i].Counter1 == 0) {
      actorList[i].Status = STATUS_PROTA_DYING_1;
      actorList[i].Counter1 = 20; // counter to next dying scene
      actorList[i].SpriteId = actorList[i].SpriteId + 1;
    }
    break;

  case STATUS_PROTA_DYING_1:
    actorList[i].Counter1--;
    if (actorList[i].Counter1 == 0) {
      // GAME OVER
 
    }
    break;



  case STATUS_PROTA_SHOOTING_0:
    actorList[i].Moving = 0; // stop moving
    if ((tmpWeapon = checkIfProtaCanShoot())==4){ //4 means no weapon has ammunition available
      // out of ammo for all weapons
      actorList[i].Status = STATUS_PROTA_NO_AMMO_0;
      actorList[i].Counter0 = 20;
      actorList[i].SpriteId = PROTA_OUTOFAMMO_0;
     // printf("%d\n", actorList[i].SpriteId);
     // getchar();
      //playSample(SFX_OUTOFAMMO);
      return;
    } else {
      currentSelectedWeapon = tmpWeapon;
      changeWeapon();
    }

    actorList[i].Status = STATUS_PROTA_SHOOTING_1;
    switch (currentSelectedWeapon) // 0-bazooka, 1-gun, 2-machinegun, 3-shotgun
    {
    case WEAPON_BAZOOKA: // bazooka
      actorList[i].Counter0 = PROTA_SHOOTING_FRAMES;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? PROTA_SHOOTING_BAZOOKA_RIGHT_0
                                  : PROTA_SHOOTING_BAZOOKA_LEFT_0;
      break;
    case WEAPON_GUN:                                 // gun
      actorList[i].Counter0 = PROTA_SHOOTING_FRAMES; // fast
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? PROTA_SHOOTING_GUN_RIGHT_0
                                  : PROTA_SHOOTING_GUN_LEFT_0;
      break;
    case WEAPON_MACHINEGUN:
      // hit
      index = getNextHittableActorIndex(i);
      if (index != 255) // found hittable actor
      {
        actorList[index].Status = actorList[index].IAmHitStatus;
        addScore(1);

      } // machinegun
      playSample(SFX_GUN);
      actorList[i].Counter0 = PROTA_SHOOTING_FRAMES / 4; // very fast
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? PROTA_SHOOTING_MACHINEGUN_RIGHT_0
                                  : PROTA_SHOOTING_MACHINEGUN_LEFT_0;
      break;
    case WEAPON_SHOTGUN: // shotgun
      // hit
      index = getNextHittableActorIndex(i);
      if (index != 255) // found hittable actor
      {
        actorList[index].Status = actorList[index].IAmHitStatus;
        addScore(2);
      }
      playSample(SFX_SHOTGUN);
      actorList[i].Counter0 = PROTA_SHOOTING_FRAMES * 2;
      actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                  ? PROTA_SHOOTING_RIGHT_0
                                  : PROTA_SHOOTING_LEFT_0;
      break;
    }
    break;

  case STATUS_PROTA_SHOOTING_1:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Status = STATUS_PROTA_SHOOTING_2;
      switch (
          currentSelectedWeapon) // 0-bazooka, 1-gun, 2-machinegun, 3-shotgun
      {
      case WEAPON_BAZOOKA: // bazooka
        actorList[i].Counter0 =
            PROTA_SHOOTING_FRAMES + PROTA_SHOOTING_FRAMES / 4;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? PROTA_SHOOTING_BAZOOKA_RIGHT_1
                                    : PROTA_SHOOTING_BAZOOKA_LEFT_1;
        break;
      case WEAPON_GUN: // gun
        // hit
        index = getNextHittableActorIndex(i);
        if (index != 255) // found hittable actor
        {
          actorList[index].Status = actorList[index].IAmHitStatus;
          addScore(3);
        }
        playSample(SFX_GUN);
        actorList[i].Counter0 = PROTA_SHOOTING_FRAMES; // fast
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? PROTA_SHOOTING_GUN_RIGHT_1
                                    : PROTA_SHOOTING_GUN_LEFT_1;
        break;
      case WEAPON_MACHINEGUN:                              // machinegun
        actorList[i].Counter0 = PROTA_SHOOTING_FRAMES / 2; // very fast
        // actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT) ?
        // PROTA_SHOOTING_MACHINEGUN_RIGHT_0 : PROTA_SHOOTING_MACHINEGUN_LEFT_0;
        break;
      case WEAPON_SHOTGUN: // shotgun
        actorList[i].Counter0 =
            PROTA_SHOOTING_FRAMES * 2 + PROTA_SHOOTING_FRAMES;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? PROTA_SHOOTING_RIGHT_1
                                    : PROTA_SHOOTING_LEFT_1;
        break;
      }
    }
    break;

  case STATUS_PROTA_SHOOTING_2:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {

      switch (
          currentSelectedWeapon) // 0-bazooka, 1-gun, 2-machinegun, 3-shotgun
      {
      case WEAPON_BAZOOKA: // bazooka
        // hit
        index = getNextHittableActorIndex(i);
        if (index != 255) // found hittable actor
        {
          actorList[index].Status =
              actorList[index].IAmHitStatus + 1; // exploding status
              addScore(4);
          // searches next close enemy to one just killed ... chance for a
          // double kill!
          indexNext = getNextHittableActorIndexForBazooka(index);
          if (indexNext != 255) {
            if (actorList[index].Life != 0 &&
                getActorsDistanceAbs(index, indexNext) <
                    50) { // so if it's so close
              actorList[indexNext].Status =
                  actorList[indexNext].IAmHitStatus + 1; // exploding status
              addScore(3);
              writeOnPrinterArea("BAZOOKA DOUBLE  KILL"); 
            }
          }
        }
        playSample(SFX_BOOM);
        actorList[i].Counter0 =
            PROTA_SHOOTING_FRAMES + PROTA_SHOOTING_FRAMES / 2;
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? PROTA_SHOOTING_BAZOOKA_RIGHT_2
                                    : PROTA_SHOOTING_BAZOOKA_LEFT_2;
        actorList[i].Status = STATUS_PROTA_SHOOTING_3;
        break;
      case WEAPON_GUN:                                 // gun
        actorList[i].Counter0 = PROTA_SHOOTING_FRAMES; // fast
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? PROTA_SHOOTING_GUN_RIGHT_2
                                    : PROTA_SHOOTING_GUN_LEFT_2;
        actorList[i].Status = STATUS_PROTA_SHOOTING_3;
        break;
      case WEAPON_MACHINEGUN:                              // machinegun
        actorList[i].Counter0 = PROTA_SHOOTING_FRAMES / 2; // very fast
        actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                    ? PROTA_STILL_RIGHT
                                    : PROTA_STILL_LEFT;
        actorList[i].Status = STATUS_PROTA_SHOOTING_3;
        break;
      case WEAPON_SHOTGUN:       // shotgun
        actorList[i].Moving = 1; // allow movement
        actorList[i].SpeedX.SpeedXWord = 0x0000;
        actorList[i].Status = STATUS_PROTA_PLAYER_CONTROL;
        break;
      }
    }
    break;

  case STATUS_PROTA_SHOOTING_3:
    actorList[i].Counter0--;
    if (actorList[i].Counter0 == 0) {
      actorList[i].Moving = 1; // allow movement
      actorList[i].SpeedX.SpeedXWord = 0x0000;
      actorList[i].Status = STATUS_PROTA_PLAYER_CONTROL;
    }
    break;


        case STATUS_PROTA_NO_AMMO_0:
          actorList[i].Counter0--;
          if (actorList[i].Counter0 == 0) {
            actorList[i].Status = STATUS_PROTA_NO_AMMO_1;
            actorList[i].Counter0 = 30;
            actorList[i].SpriteId = PROTA_OUTOFAMMO_1;
          }
          break;
        
        case STATUS_PROTA_NO_AMMO_1:
          actorList[i].Counter0--;
          if (actorList[i].Counter0 == 0) {
            actorList[i].Status = STATUS_PROTA_NO_AMMO_2;
            actorList[i].Counter0 = 20;
            actorList[i].SpriteId = PROTA_OUTOFAMMO_0;
          }
          break;

        case STATUS_PROTA_NO_AMMO_2:
          actorList[i].Counter0--;
          if (actorList[i].Counter0 == 0) {
            actorList[i].Moving = 1; // allow movement
            actorList[i].SpeedX.SpeedXWord = 0x0000;

            if (controllerStatus == SCAN_SPACE) {
              actorList[i].SpriteId = PROTA_OUTOFAMMO_1;
              actorList[i].Status = STATUS_PROTA_NO_AMMO_1;
              actorList[i].Counter0 = 30;
            } else {
              actorList[i].SpriteId = (actorList[i].Direction == ACTOR_RIGHT)
                                          ? PROTA_STILL_RIGHT
                                          : PROTA_STILL_LEFT;
              actorList[i].Status = STATUS_PROTA_PLAYER_CONTROL; // JUST in case , probably not needed
            }
          }
          break;
  
  }

}

void protaKillLogic(int i) {}

void protaUpdateScenesLogic(int i) {
  if (actorList[i].Status == STATUS_PROTA_PLAYER_CONTROL &&
      actorList[i].SpeedX.SpeedXWord != 0) {
    // 6 scenes per side
    if ((ticks & 0x07) == 0) {
      protaUpdateScenesLogicCore(i);
    }
  }
}

void protaUpdateScenesLogicCore(int i) {
  unsigned char snumber;
  snumber = actorList[i].SpriteId + 1;

  if (currentSelectedWeapon != WEAPON_GUN) { // weapon is not gun
    if (actorList[i].Direction == ACTOR_RIGHT) {
      if (snumber > PROTA_RUN_RIGHT_5 || snumber < PROTA_RUN_RIGHT_0) {
        snumber = PROTA_RUN_RIGHT_0;
      }
    } else {
      if (snumber > PROTA_RUN_LEFT_5 || snumber < PROTA_RUN_LEFT_0) {
        snumber = PROTA_RUN_LEFT_0;
      }
    }
  } else { // selected weapon is gun
    if (actorList[i].Direction == ACTOR_RIGHT) {
      if (snumber > PROTA_RUN_NO_WEAPON_RIGHT_5 ||
          snumber < PROTA_RUN_NO_WEAPON_RIGHT_0) {
        snumber = PROTA_RUN_NO_WEAPON_RIGHT_0;
      }
    } else {
      if (snumber > PROTA_RUN_NO_WEAPON_LEFT_5 ||
          snumber < PROTA_RUN_NO_WEAPON_LEFT_0) {
        snumber = PROTA_RUN_NO_WEAPON_LEFT_0;
      }
    }
  }
  actorList[i].SpriteId = snumber;
}


void protaPlayerControl(int i) {
  unsigned int remainder;
  unsigned char index;

  if (controllerStatus == SCAN_RIGHT &&
      actorList[i].X.Xbytes.X <= streetEndPixels + ACTOR_UPPER_STREET_MAX) {
    if (actorList[i].Direction == ACTOR_LEFT) {
      actorList[i].Direction = ACTOR_RIGHT;
      protaUpdateScenesLogicCore(i);
    }
    actorSetSpeedX(i, PROTA_SPEED);
  } else if (controllerStatus == SCAN_LEFT &&
             actorList[i].X.Xbytes.X >= ACTOR_LOWER_STREET_MIN) {
    if (actorList[i].Direction == ACTOR_RIGHT) {
      actorList[i].Direction = ACTOR_LEFT;
      protaUpdateScenesLogicCore(i);
    }
    actorSetSpeedX(i, -PROTA_SPEED);
  } else if (controllerStatus == SCAN_DOWN &&
             previousControllerStatus != SCAN_DOWN) { // turn -90
    // destroy any other updateRequests
    updateRequests |= 0x0004;
    actorSetSpeedX(i, 0);
  } else if (controllerStatus == SCAN_UP &&
             previousControllerStatus != SCAN_UP) { // turn +90
    // destroy any other updateRequests
    updateRequests |= 0x0008;
    actorSetSpeedX(i, 0);
  } else if (controllerStatus ==
             SCAN_SPACE /*&& previousControllerStatus != SCAN_SPACE*/) {
    // sampleNumber = sampleNumber + (ticks & 0x01); // 0 or 1
    // playSample(SFX_SHOTGUN);
    // fire your cannons!
    // first we need to check if there is still ammunition
    // if so, let's shoot
    actorList[i].Status = STATUS_PROTA_SHOOTING_0;

    updateAmmunition(-1, currentSelectedWeapon);
    
    //bossesKilledAtTheMoment++;
    //updateBossesFaces();
    //writeOnPrinterArea("MULILINE DEMO   WHERE PAUL KERSEY WRITES STUFF 0123456789");
    //draw the piece of damage bar
    //drawInjuryBar(injuryBarFull, actorList[i].Life);

    //actorList[i].Life -=2;

  } else if (controllerStatus == SCAN_M && previousControllerStatus != SCAN_M) {
    currentSelectedWeapon = (currentSelectedWeapon + 1) & 0x03; // between 0-3
    changeWeapon();
  } else if (controllerStatus == SCAN_ENTER &&
             previousControllerStatus != SCAN_ENTER) {
    // enter door
    // check if prota is close enough to a door
    if (((masterMap[getMasterMapXYOffset(masterMapLocationX,
                                         masterMapLocationY)] & 0x0f) 
        & (0x01 << lookAtDirection)) !=0) { // N-> 0001, E-> 0010, S-> 0100, W-> 1000
      remainder = actorList[i].X.Xbytes.X % 320;
      if (160 - 12 < remainder && remainder < 160 + 12) {
        updateRequests |= 0x0010; // enter door
      }
    }

  } else { // stop
    // set right looking at
    if (actorList[i].Direction == ACTOR_RIGHT) {
      actorList[i].SpriteId =
          currentSelectedWeapon != WEAPON_GUN
              ? PROTA_STILL_RIGHT
              : PROTA_STILL_NO_WEAPON_RIGHT-1; // next func increases this
                                             // straight away
                                       
    } else if (actorList[i].Direction == ACTOR_LEFT) {
      actorList[i].SpriteId =
          currentSelectedWeapon != WEAPON_GUN
              ? PROTA_STILL_LEFT
              : PROTA_STILL_NO_WEAPON_LEFT-1; // next func increases this straight
                                            // away
                                             if (actorList[i].SpriteId==PROTA_STILL_NO_WEAPON_LEFT) {
                                              delayALot();
                                             }

    }
    actorSetSpeedX(i, 0);
  }
}

void changeWeapon()
{
  updateAmmunition(0, currentSelectedWeapon);
  overwriteBufferWithAnotherBufferExt(
      frameBufferOnRam + (DASHBOARD_WEAPON_Y * 384) +
          (DASHBOARD_WEAPON_X + 32),
      weaponsOnDashboard + ((32 * 16) * currentSelectedWeapon), 32, 16,
      GAME_SCREEN_WIDTH + 64);
}

// returns 4 if cannot shoot, 0,1,2,3 weapon can shoot (if ammunition not available, returns next weapon that can shoot)
unsigned char checkIfProtaCanShoot() {
  int count;
  unsigned char originalWeapon;

  count = 4;
  originalWeapon = currentSelectedWeapon;
  while(ammunition[originalWeapon]==0){
    count--;
    if (count==0){  
      return 4; // cannot shoot
    }
    originalWeapon = (originalWeapon + 1) & 0x03; // between 0-3
  }
  return originalWeapon;
}

