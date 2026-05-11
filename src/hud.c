#include "hud.h"
#include "actors.h"
#include "glmain.h"
#include "printer.h"
#include "text.h"
#include "video.h"
#include <stdio.h>

void updateScoreOnDashboard() {
  // Update the score display on the dashboard
  char scoreString[7];

  // Clear the previous score display
  // Clean previous bars score & high score
  overwriteBufferWithAnotherBufferExtClipped(
      frameBufferOnRam + (384 * (160 - 23)) + 32 + 89, injuryBarEmpty, 50,
      HEIGHTBAR, GAME_SCREEN_WIDTH + 64, 27);
  overwriteBufferWithAnotherBufferExtClipped(
      frameBufferOnRam + (384 * (160 - 23 + 8)) + 32 + 89, injuryBarEmpty, 50,
      HEIGHTBAR, GAME_SCREEN_WIDTH + 64, 27);

  sprintf(scoreString, "%04d", score);
  printString6x6(frameBufferOnRam + (384 * (160 - 23)) + 32 + 89, scoreString,
                 fontb6x6);
  sprintf(scoreString, "%04d", highScore);
  printString6x6(frameBufferOnRam + (384 * (160 - 23 + 8)) + 32 + 89,
                 scoreString, fontb6x6);
}

void addScore(int value, int actorIndex) {

  if (actorList[actorIndex].Id == ACTOR_OLDLADY_ID || actorList[actorIndex].Id == ACTOR_POLI_ID) {
    value = value * -1; // subtract points when prota hits innocents
    if (innocentsKilled<100) { // don't increase this beyond 100
      innocentsKilled++;
      if (innocentsKilled==MAX_INNOCENTS_KILLED){
        writeOnPrinterArea("MANY INNOCENTS  WERE KILLED");
        hittableActorsByActor[COPS_KILL_PROTA_LOCATION]=ACTOR_PROTA_ID; // now cops can kill prota
      } else {
        if (innocentsKilled<MAX_INNOCENTS_KILLED){
          writeOnPrinterArea("DO NOT HURT     INNOCENTS");
        }
      }
    }
  }

  score += value;
  if (score<0){
    score = 0;
  }
  if (highScore < score) {
    highScore = score; // update high score
  }
  updateRequests |= 0x0080; // set bit7 to request score update on dashboard
}

void updateAmmoOnDashboard() {
  char ammoString[4];

  // clean previous ammo copying from black scoreboard area
  overwriteBufferWithAnotherBufferExtClipped(
      frameBufferOnRam + (384 * (160 - 23 + 8 + 35 + 2 - 3)) + 32 + 227,
      frameBufferOnRam + (384 * (160 - 23 + 8 + 35)) + 32 + 145,
      GAME_SCREEN_WIDTH + 64, 6, GAME_SCREEN_WIDTH + 64, 20);
  //
  sprintf(ammoString, "%03d", ammunition[currentSelectedWeapon]);
  printString6x6(frameBufferOnRam + (384 * (160 - 23 + 8 + 35 + 2 - 3)) + 32 +
                     227,
                 ammoString, fontb6x6);
}

void updateAmmunition(int value, unsigned char weapon) {
  if (value < 0) {
    if (ammunition[weapon] > 0) {
      ammunition[weapon] += value; // subtract (value it's negative)
    } // else not enough amunition
  } else {
    if ((ammunition[weapon] + value) < 1000) {
    }
    ammunition[weapon] += value; // add
  }
  updateRequests |= 0x0100; // set bit8 to request ammunition update
}

void updateCompassOnScreen() {
  unsigned char *compassPtr;

  compassPtr = compass + (lookAtDirection * 23 * 24);

  // overwrite compass on screen
  overwriteBufferWithAnotherBufferExt(
      frameBufferOnRam + (384 * (160 - 23 + 8 - 5)) + 32 + 181, compassPtr, 23,
      24, GAME_SCREEN_WIDTH + 64);
}

void updateBossesFaces() {

  switch (bossesKilledAtTheMoment) {
  case 0:
    return;
    break;
  case 1:
    blitSpriteOnBuffer(frameBufferOnRam, xFace, 241, 138, 12, 11);
    break;
  case 2:
    blitSpriteOnBuffer(frameBufferOnRam, xFace, 241 + 16, 138, 12, 11);
    break;
  case 3:
    blitSpriteOnBuffer(frameBufferOnRam, xFace, 241 + 32, 138, 12, 11);
    break;
  case 4:
    blitSpriteOnBuffer(frameBufferOnRam, xFace, 241, 136 + 18, 12, 11);
    break;
  case 5:
    blitSpriteOnBuffer(frameBufferOnRam, xFace, 241 + 16, 136 + 18, 12, 11);
    break;
  case 6:
    blitSpriteOnBuffer(frameBufferOnRam, xFace, 241 + 32, 136 + 18, 12, 11);
    return;
    break;
  }

  // overwriteBufferWithAnotherBufferExt(xSignDst,
  //                                     xFace, 12, 11, GAME_SCREEN_WIDTH + 64);
}
