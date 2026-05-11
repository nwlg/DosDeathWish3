#include <stdio.h>
#include <stdlib.h>
#include <dos.h>
#include "main.h"
#include "glmain.h"
#include "gslgame.h"
#include "video.h"
#include "actors.h"
#include "map.h"
#include "sound.h"
#include "sprites.h"
#include "text.h"

unsigned char gameStatus;
unsigned char gameSubStatus;
unsigned char gameOverFlag;
unsigned char gamePausedFlag;

unsigned char lookAtDirection; // 0 North, 1 East, 2 South , 3 West
unsigned char masterMapLocationX;
unsigned char masterMapLocationY;
unsigned long protaWorldX;    // bits 0-7 fraction (8 bits), bits 8-25 int (24 bits)
unsigned long protaWorldY;    // bits 0-7 fraction (8 bits), bits 8-25 int (24 bits)

unsigned char streetStart;       // on the main map  X or Y depending on lookatDirection
unsigned char streetEnd;
unsigned short streetEndPixels;

unsigned char minimapLayersStatus;  //bit 0->prota

unsigned short updateRequests;   // bit0->1 request update minimap
                                // bit1->1 update prota minimapLayerStatus
                                // bit2->1 turn +90
                                // bit3->1 turn -90
                                // bit4->1 enter door
                                // bit5->1 printer busy writting something out
                                // bit6->1 update injury meter
                                // bit7->1 update score on dashboard

                                // bit 8-> update weapon ammo

unsigned char controllerStatus;
unsigned char previousControllerStatus;
unsigned char protaActorIndex;

unsigned char currentSelectedWeapon;  // 0-bazooka, 1-gun, 2-machinegun, 3-shotgun

unsigned char *openingScreen;

unsigned char potentiallyCatchable;

signed int score;
unsigned int highScore;

unsigned short ammunition[4]; // 0-bazooka, 1-gun, 2-machinegun, 3-shotgun
unsigned char bossesKilledAtTheMoment; // 0-6, 5 semibosses and 6 main boss

unsigned char innocentsKilled;
unsigned short peacefulSpawnTicks;
unsigned char copsTrustMessagePending;
unsigned short copsTrustMessageTicks;

unsigned char debugKeyPressed;//TODO: remove

void initStatusAndSubStatus() {
  gameStatus = 0;
  gameSubStatus = 0;
}

void nextStatus() {
  gameStatus++;
  gameSubStatus = 0;
}
void nextSubStatus() { gameSubStatus++; }

void gameLogicMain() {
  // read controls
  previousControllerStatus=controllerStatus;
  controllerStatus = getControllerStatus();
  //printf("%x\n",controllerStatus);

  // based on gameStatus
  switch (gameStatus) {
  case GAMESTATUS_INTRO:
    gameLogicIntro();
    break;
  case GAMESTATUS_MENU:
    gameLogicMenu();
    break;
  case GAMESTATUS_GAME:
    gameLogicGame();
    break;
  case GAMESTATUS_CREDIT_SCENE:
    gameLogicCreditScene();
    break;
  case GAMESTATUS_EXIT:
    gameLogicExit();
    // break is not needed in here.
  default:
    printf("gameStatus not found!\n");
    exit(1);
  }
}

void gameLogicIntro() {
  set_video_mode(0X13);

  loadPaletteMCGA("bin\\openpal.bin");
  openingScreen = loadBinaryFile("bin\\opening.raw", 320 * 200);

  overwriteBufferWithAnotherBufferExt((char *)SCREEN_LIN_ADDR, openingScreen, 320, 200, 320);
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + 32, openingScreen, 320, 200, GAME_SCREEN_WIDTH + 64);

  // Fixed opening delay. waitVBlank() may return immediately if already inside
  // vertical retrace, so use DOS timing here instead of counting frames.
  delay(500);
  controllerStatus = 0; // cleans key, so it doesn't start game straight away

  loadSprites();
  loadFont();
  //load mastermap
  masterMap = loadBinaryFile("bin\\map\\mmap.raw",MASTER_MAP_WIDTH*MASTER_MAP_HEIGHT);
  //load mapresources
  initMapResources();
  previousControllerStatus=0;
  gameOverFlag = 1;
  gamePausedFlag = 0;

  fullMiniMapBitmapOnRam = (unsigned char *)malloc(MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH*MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  fullMiniMapBitmapOnRamMulticolor = (unsigned char *)malloc(MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH*MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  fullMiniMapBitmapItemsAndPersistentActors = (unsigned char *)malloc(MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH*MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  onScreenMiniMapBitmapItemsAndBossesSprite = (unsigned char *)malloc(7*4*7*4);
  initFirstTimeOnMemoryBitmapMiniMap();

  musicReplayerEnabled = 1;

  nextStatus();
}

void gameLogicMenu() {
  // based on gameSubStatus
  hittableActorsByActor[COPS_KILL_PROTA_LOCATION]=ACTOR_ENEMY0_ID;
  gameLogicGame();

}

void gameLogicGame() {
  // based on gameSubStatus
  switch (gameSubStatus) {
  case GAMESUBSTATUS_GAME_INIT:
    gameSubstatus_Game_Init();
    break;
  case GAMESUBSTATUS_GAME_STARTSTAGE:
    gameSubstatus_Game_StartStage();
    break;
  case GAMESUBSTATUS_GAME_STARTSCREEN:
    gameSubstatus_Game_StartScreen();
    break;
  case GAMESUBSTATUS_GAME_MAINLOOP:
    gameSubstatus_Game_MainLoop();
    break;
  case GAMESUBSTATUS_GAME_ENDSCREEN:
    gameSubstatus_Game_EndScreen();
    break;
  case GAMESUBSTATUS_GAME_ENDSTAGE:
    gameSubstatus_Game_EndStage();
    break;
  case GAMESUBSTATUS_GAME_EXIT:
    gameSubstatus_Game_Exit();
    break;
  default:
    printf("gameSubStatus not found!\n");
    exit(1);
  }
}


void gameLogicCreditScene() {


  // based on gameSubStatus
  switch (gameSubStatus) {
  case GAMESUBSTATUS_CREDIT_SCENE_INIT:
    gameSubstatus_CreditScene_Init();
    break;
  case GAMESUBSTATUS_CREDIT_SCENE_STARTSTAGE:
    gameSubstatus_CreditScene_StartStage();
    break;
  default:
    printf("gameSubStatus not found!\n");
    exit(1);
  }
}


void gameLogicExit() {
  // based on gameSubStatus
  printf("Ending game flawless.\n");
  printf("%i ticks.\n", ticks);
  exit(0);
}

unsigned char getControllerStatus() {
  if (lastMakeScan != 0 && keyboardState[lastMakeScan] != 0) {
    return lastMakeScan;
  }

  if (keyboardState[SCAN_RIGHT] != 0) {
    return SCAN_RIGHT;
  }
  if (keyboardState[SCAN_LEFT] != 0) {
    return SCAN_LEFT;
  }
  if (keyboardState[SCAN_DOWN] != 0) {
    return SCAN_DOWN;
  }
  if (keyboardState[SCAN_UP] != 0) {
    return SCAN_UP;
  }
  if (keyboardState[SCAN_SPACE] != 0) {
    return SCAN_SPACE;
  }
  if (keyboardState[SCAN_M] != 0) {
    return SCAN_M;
  }
  if (keyboardState[SCAN_ENTER] != 0) {
    return SCAN_ENTER;
  }

  return 0;
}

