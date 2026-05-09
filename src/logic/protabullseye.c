#include "protabullseye.h"
#include "../actors.h"
#include "../glmain.h"
#include "../main.h"
#include "../gslgame.h"
#include "../sound.h"


void protabullseyeLogicInit(int i) {
  actorList[i].Moving = 1;
  actorList[i].Status = STATUS_PROTABULLSEYE_PLAYER_CONTROL;
  actorList[i].Direction = ACTOR_RIGHT; // initial direction
  actorSetSpeedX(i, 0);
}

// final boss index in Counter2 . It's injected on glslgame gameSubstatus_Game_StartScreen
void protabullseyeLogicUpdate(int i) {
    unsigned short diff, distance;

  switch (actorList[i].Status) {
    case STATUS_PROTABULLSEYE_PLAYER_CONTROL:
        if (actorList[i].Life > 100){
            actorList[i].Status = STATUS_PROTABULLSEYE_DYING_0;
            return;
        } 
        if (controllerStatus == SCAN_RIGHT &&
            actorList[i].X.Xbytes.X <= streetEndPixels + ACTOR_UPPER_STREET_MAX) {
        if (actorList[i].Direction == ACTOR_LEFT) {
            actorList[i].Direction = ACTOR_RIGHT;
        }
        actorList[i].Moving = 1;
        actorSetSpeedX(i, PROTA_BULLSEYE_SPEED_X);
        } else if (controllerStatus == SCAN_LEFT &&
                actorList[i].X.Xbytes.X >= ACTOR_LOWER_STREET_MIN) {
        if (actorList[i].Direction == ACTOR_RIGHT) {
            actorList[i].Direction = ACTOR_LEFT;
        }
        actorList[i].Moving = 1;
        actorSetSpeedX(i, -PROTA_BULLSEYE_SPEED_X);
        } else if (controllerStatus == SCAN_SPACE) {
            actorList[i].Status = STATUS_PROTABULLSEYE_SHOOTING_0;
            actorList[i].Moving = 0; // stop moving
            //actual shoot TODO
            actorList[i].Counter0 = PROTABULLSEYE_SHOOTING_RATE;
            //updateAmmunition(-1, currentSelectedWeapon);
        } else { // stop
            actorSetSpeedX(i, 0);
        }
        break;

    case STATUS_PROTABULLSEYE_SHOOTING_0:
        actorList[i].Y.Ybytes.Y = actorList[i].Y.Ybytes.Y-4;
        ticks = 0;
        actorList[i].Status = STATUS_PROTABULLSEYE_SHOOTING_1;
        diff = actorList[actorList[i].Counter2].X.Xbytes.X - actorList[protaActorIndex].X.Xbytes.X;
        distance = diff > 0x7FFFu ? 0x10000u - diff : diff;
        
        if (distance <= 10) { // hit final boss if distance ??
            actorList[actorList[i].Counter2].Life--; // damage final boss
            playSample(SFX_BOOM);
        }

        if (actorList[actorList[i].Counter2].Life == 0) {
            // final boss dead, game ends , Papa Cristobal wins!
            //gameOverFlag = 1;                                   // GAME OVER begins
            actorList[protaActorIndex].Status = STATUS_PROTABULLSEYE_WINS_0; 
            actorList[protaActorIndex].Moving = 0;
            writeOnPrinterArea("MANNY FRAKER     WAS KILLED      WELL DONE");
        }
        break;

    case STATUS_PROTABULLSEYE_SHOOTING_1:
        actorList[i].Counter0--;
        if ((ticks & 0x01) == 0) {
            actorList[i].Y.Ybytes.Y = actorList[i].Y.Ybytes.Y-6;
        } else {
            actorList[i].Y.Ybytes.Y = actorList[i].Y.Ybytes.Y+6;
        }
        if (actorList[i].Counter0 == 0) {
            actorList[i].Status = STATUS_PROTABULLSEYE_PLAYER_CONTROL; //recover control
            actorList[i].Y.Ybytes.Y = ACTOR_Y;
        }
        break;

        case STATUS_PROTABULLSEYE_DYING_0:
            actorList[i].Counter3=60*4;
            actorList[i].Status = STATUS_PROTABULLSEYE_DYING_1;
            actorList[actorList[i].Counter2].Moving = 0; 
            actorList[actorList[i].Counter2].SpriteId = FINALBOSS_WALK_0; 
        break;

        case STATUS_PROTABULLSEYE_DYING_1:
            actorList[i].Counter3--;
            if (actorList[i].Counter3==0) {
                actorList[i].Status = STATUS_PROTABULLSEYE_DYING_2;
            }
        break;

        case STATUS_PROTABULLSEYE_DYING_2:
                gameOverFlag = 1;
                gameStatus = GAMESTATUS_MENU;
                gameSubStatus = GAMESUBSTATUS_GAME_INIT;
        break;

        case STATUS_PROTABULLSEYE_WINS_0:
            actorList[i].Counter3=60*4;
            actorList[i].Status = STATUS_PROTABULLSEYE_WINS_1;
            actorList[actorList[i].Counter2].Id = 0; // kill final boss
            addActor(ACTOR_EXPLOSION_ID, actorList[actorList[i].Counter2].X.Xbytes.X, actorList[actorList[i].Counter2].Y.Ybytes.Y, 
                0);
        break;

        case STATUS_PROTABULLSEYE_WINS_1:
            actorList[i].Counter3--;
            if (actorList[i].Counter3==0) {
                actorList[i].Status = STATUS_PROTABULLSEYE_WINS_2;
            }
        break;

        case STATUS_PROTABULLSEYE_WINS_2:
                gameOverFlag = 1;
                gameStatus = GAMESTATUS_CREDIT_SCENE;
                gameSubStatus = GAMESUBSTATUS_CREDIT_SCENE_INIT;
        break;


    } // end switch
}


void protabullseyeKillLogic(int i) {}

void protabullseyeUpdateScenesLogic(int i) {}
