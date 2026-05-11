#include "gslgame.h"
#include "actors.h"
#include "collision.h"
#include "glmain.h"
#include "main.h"
#include "map.h"
#include "text.h"
#include "video.h"
#include "sound.h"
#include "logic/doctorl.h"
#include "logic/protabullseye.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int phraseLengthInPixels;
int creditsScrollY;
int creditsScrollFrameCounter;

static const char *creditsTextLines[] = {
  "  A DIHALT PRODUCTION",
  "",
  "  DOS DEATH WISH 3 REMAKE",
  "",
  "  INSPIRED BY THE ORIGINAL",
  "  GREMLIN GRAPHICS CLASSIC",
  "",
  "  A RETRO ACTION EXPERIENCE",
  "",
  "  PROGRAMMING",
  "  DIHALT STUDIO  FERNANDO GARCIA",
  "                 CLEMENTE TINENA",
  ""
  "  GRAPHICS",
  "  DIHALT STUDIO",
  "",
  "  MUSIC AND SOUND",
  "                 CLEMENTE TINENA",
  "                 MANUEL DE MIGUEL",
  "",
  "  POWERED BY DOS4GW OPEN WATCOM 2",
  "",
  "  OPTIMIZED FOR VGA",
  "",
  "  SOUND BLASTER RECOMMENDED",
  "",
  "  NO DRM",
  "  NO MICROTRANSACTIONS",
  "  JUST PURE GAMEPLAY",
  "",
  "  FOR THE MSX GENERATION",
  "  LONG LIVE THE 8 BITS GAMES",
  "        AND DOS GAMING",
  "",
  "  THE STREETS ARE NOT SAFE",
  "",
  "  JUSTICE NEVER RESTS",
  "",
  "  SEE YOU IN THE STREETS BRO",
  ""
};

#define CREDITS_LINES_COUNT 39
#define CREDITS_LINE_HEIGHT 16
#define CREDITS_TEXT_LEFT 58
#define CREDITS_SCROLL_RESET_Y 200
#define CREDITS_SCROLL_FRAME_DIVIDER 4

static char normalizeCreditCharacter(char character) {
  if (character >= 'a' && character <= 'z') {
    return character - 32;
  }
  return character;
}

static void paintCreditCharacter6x6(unsigned char *dst, char character,
                                    unsigned int destWidth) {
  unsigned char srcCurrentRow;
  unsigned char *src;
  int i;

  character = normalizeCreditCharacter(character);
  if (character < '0' || character > 'Z') {
    return;
  }

  src = font6x6 + ((character - 48) * 36);

  for (srcCurrentRow = 0; srcCurrentRow < 6; srcCurrentRow++) {
    for (i = 0; i < 6; i++) {
      if (*src != 0) {
        *dst = *src;
      }
      dst++;
      src++;
    }
    dst += destWidth - 6;
  }
}

static void printCreditLine(unsigned char *dst, const char *str) {
  while (*str != '\0') {
    if (*str != ' ') {
      paintCreditCharacter6x6(dst, *str, GAME_SCREEN_WIDTH);
    }
    dst += 7;
    str++;
  }
}

void gameSubstatus_Game_Init() {

  phraseLengthInPixels = strlen(demoText) * 7; 
  memset(textBuffer, 0, TEXT_AREA_WIDTH * TEXT_AREA_HEIGHT);
  printString6x6ScrollDemo(textBuffer, demoText, font6x6);


  lookAtDirection = INITIAL_LOOKAT;
  masterMapLocationX = INITIAL_MASTERMAPLOCATION_X;
  masterMapLocationY = INITIAL_MASTERMAPLOCATION_Y;

  protaWorldX = ((masterMapLocationX * 320 + 160) << 8) & 0xFFFFFF00;
  protaWorldY = ((masterMapLocationY * 320 + 160) << 8) & 0xFFFFFF00;

  minimapLayersStatus = 0;
  score = 0;
  innocentsKilled = 0;
  updateRequests = 0x0181;
  bossesKilledAtTheMoment = 0; // CHEAT DEBUG: set 5 for testing all bosses killed from the start but final boss
  peacefulSpawnTicks = 0;
  copsTrustMessagePending = 0;
  copsTrustMessageTicks = 0;

  ammunition[0] = 10; // bazooka
  ammunition[1] = 40; // gun
  ammunition[2] = 50; // machinegun
  ammunition[3] = 20; // shotgun

  backgroundMap = (unsigned char *)malloc(320 * 9 * 128); // 9 screens max
  loadPaletteMCGA("bin\\palette.bin");
  dashboard = loadBinaryFile("bin\\dboard.raw", 320 * 65);
  bulletproofVest = loadBinaryFile("bin\\bulletPV.raw", 40 * 40);
  injuryBarEmpty = loadBinaryFile("bin\\barEmpty.raw", 50 * 7);
  injuryBarFull = loadBinaryFile("bin\\barFull.raw", 50 * 7);
  compass = loadBinaryFile("bin\\compass.raw", 23 * 96);
  xFace = loadBinaryFile("bin\\x.raw", 12 * 11);

  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 135) + 32,
                                      dashboard, 320, 65, 384);

  updateCompassOnScreen();
  // draw empty bar injurt
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 152) + 32 + 83,
                                      injuryBarEmpty, 50, 7, 384);

  // overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 149) + 32 +
  // 269,bulletproofVest, 40, 40, GAME_SCREEN_WIDTH + 64);

  weaponsOnDashboard = loadBinaryFile("bin\\weapons.raw", 32 * 64);

  cleanActors();
  currentSelectedWeapon = WEAPON_BAZOOKA;

  initPrinterArea();

  // Add prota
  
  if (gameOverFlag==0){
    protaActorIndex = addActor(ACTOR_PROTA_ID, 160, ACTOR_Y, ACTOR_RIGHT);
    writeOnPrinterArea("   GAME START");
  } else {
    protaActorIndex = addActor(ACTOR_OLDLADY_ID, 160, ACTOR_Y, ACTOR_RIGHT);
    writeOnPrinterArea("  FIRE TO START");
  }
  
  // paintCharacter6x6AtAddrTransparent(
  //     frameBufferOnRam + (384 * 160) + 64, 'P', GAME_SCREEN_WIDTH + 64);

  // printString6x6(frameBufferOnRam + (384 * 160) + 44, "PAPA CRISTOBAL");
  // printString6x6(frameBufferOnRam + (384 * (160 + 7)) + 44, "Y PAUL KERSEY");
  // printString6x6(frameBufferOnRam + (384 * (160 + 14)) + 44, "0123456789");
  
  nextSubStatus();
}

void gameSubstatus_Game_StartStage() { 
  if (gameOverFlag==0){
    initSound("bin\\inGame.vgm");    //game
  } else {
      initSound("bin\\intro.vgm"); //demo
  }
  nextSubStatus(); }

void gameSubstatus_Game_StartScreen() {
  unsigned char temporaryOldProtaIndex, index;

  cleanActorsButProta();

  if (
        (((protaWorldX >> 8) / 320) == FINALSCREEN_MASTERMAPLOCATION_X)
      &&
      (((protaWorldY >> 8) / 320) == FINALSCREEN_MASTERMAPLOCATION_Y)
  ) {
    // About to start last scene. Prota becomes a bullsteye target
      temporaryOldProtaIndex  = protaActorIndex;
      index = addActor(ACTOR_FINALBOSS_ID, 100, ACTOR_Y, 0);
      protaActorIndex = addActor(ACTOR_PROTA_BULLSEYE_ID, 160, ACTOR_Y, ACTOR_RIGHT);
      actorList[protaActorIndex].Life = actorList[temporaryOldProtaIndex].Life;
      actorList[protaActorIndex].Counter2 = index;
      // kill original prota (prota.c, Charles Bronson a.k.a. Paul Kersey a.k.a. Papa Cristobal)
      actorList[temporaryOldProtaIndex].Id = 0;
      initSound("bin\\FBoss.vgm");
    }

  getReadyProtaAtStreetLocationAndSetScreenScroll();

  updateCompassOnScreen();

  nextSubStatus();
}

/*
#     #    #    ### #     #    #       ####### ####### ######
##   ##   # #    #  ##    #    #       #     # #     # #     #
# # # #  #   #   #  # #   #    #       #     # #     # #     #
#  #  # #     #  #  #  #  #    #       #     # #     # ######
#     # #######  #  #   # #    #       #     # #     # #
#     # #     #  #  #    ##    #       #     # #     # #
#     # #     # ### #     #    ####### ####### ####### #
*/
void gameSubstatus_Game_MainLoop() {
  unsigned char aKey;

  //printf("actorList[protaActorIndex].SpriteId=%d\n", actorList[protaActorIndex].SpriteId);
    //printf("map=%04x\n",(masterMap[getMasterMapXYOffset(masterMapLocationX, masterMapLocationY)] & 0xc0));

  aKey = controllerStatus;
  if ((gameOverFlag==1) && (aKey == SCAN_SPACE)){
      aKey = getControllerStatus();
      while (aKey==getControllerStatus()){
      }

      gameOverFlag = 0; //starts the game
      gameSubStatus = 0;
      //clear controller
      controllerStatus = 0;
      nextStatus();
      return;   //Starts game
  }

  if (gameOverFlag==1){
      updateScrollingText();
  }
  initActorsSortByStreetXArray();
  sortAndGetNewActorsSortByStreetX();

  updateAllActors();

  updateScrollLogic();

  updateProtaWorldLocation();
  updateMasterMapLocation();
  paintSpritesOnScreenMemoryBuffer();
  processUpdateRequest();

  if (peacefulSpawnTicks > 0) {
    peacefulSpawnTicks--;
  }
  if (copsTrustMessagePending != 0 && copsTrustMessageTicks > 0) {
    copsTrustMessageTicks--;
    if (copsTrustMessageTicks == 0) {
      writeOnPrinterArea("COPS TRUST ON   YOU    AGAIN");
      copsTrustMessagePending = 0;
    }
  }

  spawnActors(0);
  updatePrinterAreaIfStillWritting();
}

void gameSubstatus_Game_EndScreen() { nextSubStatus(); }

void gameSubstatus_Game_EndStage() { nextSubStatus(); }

void gameSubstatus_Game_Exit() { nextStatus(); }


void gameSubstatus_CreditScene_Init() {
  loadPaletteMCGA("bin\\openpal.bin");
  if (openingScreen == NULL) {
    openingScreen = loadBinaryFile("bin\\opening.raw", 320 * 200);
  }

  initSound("bin\\credits.vgm");
  creditsScrollY = CREDITS_SCROLL_RESET_Y;
  creditsScrollFrameCounter = 0;
  overwriteBufferWithAnotherBufferExt((char *)SCREEN_LIN_ADDR, openingScreen,
                                      320, 200, GAME_SCREEN_WIDTH);

  nextSubStatus();
}


void gameSubstatus_CreditScene_StartStage(){
  int i;
  int y;

  overwriteBufferWithAnotherBufferExt((char *)SCREEN_LIN_ADDR, openingScreen,
                                      320, 200, GAME_SCREEN_WIDTH);

  for (i = 0; i < CREDITS_LINES_COUNT; i++) {
    y = creditsScrollY + (i * CREDITS_LINE_HEIGHT);
    if (y >= 0 && y <= SCREEN_HEIGHT - 6) {
      printCreditLine((unsigned char *)SCREEN_LIN_ADDR + (y * GAME_SCREEN_WIDTH) +
                      CREDITS_TEXT_LEFT,
                      creditsTextLines[i]);
    }
  }

  creditsScrollFrameCounter++;
  if (creditsScrollFrameCounter >= CREDITS_SCROLL_FRAME_DIVIDER) {
    creditsScrollFrameCounter = 0;
    creditsScrollY--;
  }

  if (creditsScrollY < -(CREDITS_LINES_COUNT * CREDITS_LINE_HEIGHT)) {
    creditsScrollY = CREDITS_SCROLL_RESET_Y;
    creditsScrollFrameCounter = 0;
  }
}

void updateAllActors() {
  int i;
  void (*updateFunction)(int i);

  potentiallyCatchable = 255;
  for (i = 0; i < MAX_NUMBER_ACTORS; i++) {
    if (actorList[i].Id != 0) {
      updateFunction = actorList[i].LogicUpdate;
      updateFunction(i);
      updateActorLocationBasedOnSpeed(
          i); // Engine automatically updates X and Y actor location based on
              // SpeedX and SpeedY
      discardActorNotInboundsAndUpdateIsVisibleFlag(i);
      updateSpriteScene(i); // checks if actor is not present
    }

    if ( ((gameOverFlag==1) && (i != protaActorIndex))
        || (gameOverFlag==0)
    ){
         potentiallyCatchableActorLogic(i); // This is for doctors! 
    }
  }
}

void potentiallyCatchableActorLogic(int i) {
  if ((potentiallyCatchable == 255) && (actorList[i].Id != 0) &&
      (actorList[i].Life == 0)) {
    if ((actorList[i].Status != actorList[i].IAmHitStatus + 1) &&
        (actorList[i].Id != ACTOR_EXPLOSION_ID) &&
        (actorList[i].CaughtByDoctor == DOCTOR_PATIENT_AVAILABLE_TO_BE_SAVED)) {

      potentiallyCatchable = i;
    }
  }
}

void paintSpritesOnScreenMemoryBuffer() {
  int i;
  void (*updateFunction)(int i);

  for (i = 0; i < MAX_NUMBER_ACTORS; i++) {
    if ((actorList[i].Id != 0) && ((actorList[i].StatusFlags & 0x01) !=
                                   0)) { // it's active and it's visible

      if (actorList[i].Id == ACTOR_PROTA_BULLSEYE_ID &&
          actorList[i].Status >= STATUS_PROTABULLSEYE_DYING_0 &&
          actorList[i].Status <= STATUS_PROTABULLSEYE_DYING_2) {
        continue;
      }

      // if (i==protaActorIndex){
      //   //printf("--actorList[i].SpriteId=%d\n", actorList[i].SpriteId);
      //   printf("prota SpriteId=%d\n",actorList[i].SpriteId);
      // }

      blitSpriteOnBuffer(
          frameBufferOnRam, spriteInfoList[actorList[i].SpriteId].src,
          (actorList[i].X.Xbytes.X +
           spriteInfoList[actorList[i].SpriteId].centerOffsetX) -
              currentMapPivot + 32,
          actorList[i].Y.Ybytes.Y +
              spriteInfoList[actorList[i].SpriteId].centerOffsetY,
          spriteInfoList[actorList[i].SpriteId].width,
          spriteInfoList[actorList[i].SpriteId].height);
    }
  }
}

void updateScrollLogic() {

  if (actorList[protaActorIndex].X.Xbytes.X < 160) {
    currentMapPivot = 0;
  } else if (actorList[protaActorIndex].X.Xbytes.X > streetEndPixels) {
    currentMapPivot = streetEndPixels - 160;
  } else {
    currentMapPivot = actorList[protaActorIndex].X.Xbytes.X - 160;
  }
}

// Updates protaWorldX || protaWorldY based on lookAtDirection & prota
// SpeedXWord
void updateProtaWorldLocation() {
  // based where Papa Cristobal is facing, alters X or Y
  // Warning! be aware we are adding or substracting SpeedXWord because is the
  // actor movement but it's not based on worlmap, it's based on current street
  if (actorList[protaActorIndex].Moving != 0) {
    switch (lookAtDirection) {
    case LOOKAT_NORTH:
      // Positive X
      protaWorldX = protaWorldX +
                    (signed long)actorList[protaActorIndex]
                        .SpeedX.SpeedXWord; // bits 0-7 fraction, bits 8-25 int
      break;
    case LOOKAT_EAST:
      // Positive Y
      protaWorldY = protaWorldY +
                    (signed long)actorList[protaActorIndex]
                        .SpeedX.SpeedXWord; // bits 0-7 fraction, bits 8-25 int
      break;
    case LOOKAT_SOUTH:
      // Negative X
      protaWorldX = protaWorldX -
                    (signed long)actorList[protaActorIndex]
                        .SpeedX.SpeedXWord; // bits 0-7 fraction, bits 8-25 int
      break;
    case LOOKAT_WEST:
      // Negative Y
      protaWorldY = protaWorldY -
                    (signed long)actorList[protaActorIndex]
                        .SpeedX.SpeedXWord; // bits 0-7 fraction, bits 8-25 int
    }
  }
}

void updateMasterMapLocation() {
  unsigned char newX, newY;
  // find out where in the world is Papa Cristobal
  // X Y /320
  newX =
      (unsigned char)((unsigned short)((protaWorldX >> 8) & 0x0000FFFF) / 320);
  newY =
      (unsigned char)((unsigned short)((protaWorldY >> 8) & 0x0000FFFF) / 320);
  if (newX != masterMapLocationX || newY != masterMapLocationY) {
    masterMapLocationX = newX;
    masterMapLocationY = newY;
    updateRequests = updateRequests | 0x0001;
  }

  // blinking prota on minimap
  if ((ticks & 0x0F) == 0) {
    if ((updateRequests & 0x02) == 0) {
      updateRequests = updateRequests | 0x0002;
    } else {
      updateRequests = updateRequests & 0xFFFD;
    }
    // updateRequests = (updateRequests & 0xfd) |
    //                  (!(updateRequests & 0x02)); // oposite b1
  }
}



// based on actorIndex (an actor X,Y on current street), streetStart and streetEnd
void updateMasterMapLocationXYAndProtaWorldXY(int actorIndex) {
   switch (lookAtDirection) {
    case LOOKAT_NORTH:
      protaWorldX = (((streetStart*320) + actorList[actorIndex].X.Xbytes.X ) << 8) & 0xFFFFFF00; ;
      // protaWorldY remains the same
    break;
    case LOOKAT_SOUTH:
      protaWorldX = (((streetStart*320) - actorList[actorIndex].X.Xbytes.X ) << 8) & 0xFFFFFF00; ;
      // protaWorldY remains the same
    break;
    case LOOKAT_EAST:
      protaWorldY = (((streetStart*320) + actorList[actorIndex].Y.Ybytes.Y ) << 8) & 0xFFFFFF00; ;
      // protaWorldX remains the same
    break;
    case LOOKAT_WEST:
      protaWorldY = (((streetStart*320) - actorList[actorIndex].Y.Ybytes.Y ) << 8) & 0xFFFFFF00; ;
      // protaWorldX remains the same
  }
  masterMapLocationX = ((protaWorldX & 0xFFFFFF00)>>8)/320;
  masterMapLocationY = ((protaWorldY & 0xFFFFFF00)>>8)/320;
 }



void processUpdateRequest() {  
  if ((updateRequests & 0x0001) != 0) {
    updateDetailMiniMapOnScreenByLookAtDirection();
    updateRequests = updateRequests & 0xFFFE; // clear bit0
  }
  if ((updateRequests & 0x0002) != 0) {
    updateMinimapLayerItemsAndBosses();
    updateProtaBlinkOnMiniMap();
    updateRequests = updateRequests & 0xFFFD; // clear bit1
  }
  if ((updateRequests & 0x0004) != 0) {
    lookAtDirection = (lookAtDirection + 1) & 0x0003; //+90
    gameSubStatus = GAMESUBSTATUS_GAME_STARTSCREEN;
    updateRequests = updateRequests & 0xFFFB; // clear bit2
  }
  if ((updateRequests & 0x0008) != 0) {
    lookAtDirection = (lookAtDirection - 1) & 0x0003; //-90
    gameSubStatus = GAMESUBSTATUS_GAME_STARTSCREEN;
    updateRequests = updateRequests & 0xFFF7; // clear bit3
  }
  if ((updateRequests & 0x0010) != 0) {               // enter door

    if ( (   
      (((protaWorldX >> 8) / 320) == FINALSCREEN_TRIGGER_MASTERMAPLOCATION_X)
      &&
      (((protaWorldY >> 8) / 320) == FINALSCREEN_TRIGGER_MASTERMAPLOCATION_Y))
          && 
          (bossesKilledAtTheMoment < 5)
        ) {
        writeOnPrinterArea("RESTRICTED      ACCESS          YOU MUST KILL   ALL THE BOSSES");

      }else{

      lookAtDirection = (lookAtDirection + 2) & 0x0003; // turns 180degrees
      gameSubStatus = GAMESUBSTATUS_GAME_STARTSCREEN;
      switch (lookAtDirection) {
      case LOOKAT_NORTH:
        // it was looking a door at South,
        protaWorldY =
            protaWorldY + (320 << 8); // bits 0-7 fraction, bits 8-25 int
        break;
      case LOOKAT_SOUTH:
        // it was looking a door at North
        protaWorldY =
            protaWorldY - (320 << 8); // bits 0-7 fraction, bits 8-25 int
        break;
      case LOOKAT_EAST:
        // it was looking a door at West
        protaWorldX =
            protaWorldX - (320 << 8); // bits 0-7 fraction, bits 8-25 int
        break;
      case LOOKAT_WEST:
        // it was looking a door at East
        protaWorldX =
            protaWorldX + (320 << 8); // bits 0-7 fraction, bits 8-25 int
        break;
      }
    }
    updateRequests = updateRequests & 0xFFEF; // clear bit4
  }

  if ((updateRequests & 0x0040) != 0) {
    drawInjuryBar(injuryBarFull, actorList[protaActorIndex].Life);
    updateRequests = updateRequests & 0xFFBF; // clear bit6
  }
  if ((updateRequests & 0x0080) != 0) {
    updateScoreOnDashboard();
    updateRequests = updateRequests & 0xFF7F; // clear bit7
  }
  if ((updateRequests & 0x0100) != 0) {
    updateAmmoOnDashboard();
    updateRequests = updateRequests & 0xFEFF; // clear bit7
  }
  // updateRequests = 0; // All requests processed
}

// lookAtDirection is already set!!!
void getReadyProtaAtStreetLocationAndSetScreenScroll() {
  unsigned long temp;
  unsigned long offset;

  // it needs lookAtDirection; // 0 North, 1 East, 2 South , 3 West
  //  masterMapLocationX;
  //  masterMapLocationY;

  updateMasterMapLocation();
  updateRequests = updateRequests | 0x0081;

  getReadyStreet();

  switch (lookAtDirection) {
  case LOOKAT_NORTH:
    temp = (protaWorldX >> 8) & 0x0000FFFF;
    offset = (unsigned long)streetStart * 320; // streetStart must be X related
    actorList[protaActorIndex].X.Xbytes.X = (unsigned short)(temp - offset);
    streetEndPixels = (((streetEnd - streetStart) + 1) * 320) - 160;
    break;
  case LOOKAT_EAST:
    temp = (protaWorldY >> 8) & 0x0000FFFF;
    offset = (unsigned long)streetStart * 320; // streetStart must be Y related
    actorList[protaActorIndex].X.Xbytes.X = (unsigned short)(temp - offset);
    streetEndPixels = (((streetEnd - streetStart) + 1) * 320) - 160;
    break;
  case LOOKAT_SOUTH:
    temp = (protaWorldX >> 8) & 0x0000FFFF; // streetStart must be X related
    offset =
        (unsigned long)((streetStart + 1) * 320); // greater than previous temp
    actorList[protaActorIndex].X.Xbytes.X = (unsigned short)(offset - temp);
    streetEndPixels = (((streetStart - streetEnd) + 1) * 320) - 160;
    break;
  case LOOKAT_WEST:
    temp = (protaWorldY >> 8) & 0x0000FFFF; // streetStart must be Y related
    offset =
        (unsigned long)((streetStart + 1) * 320); // greater than previous temp
    actorList[protaActorIndex].X.Xbytes.X = (unsigned short)(offset - temp);
    streetEndPixels = (((streetStart - streetEnd) + 1) * 320) - 160;
    break;
  }
}

/*
 ####  #####    ##   #    # #    #   # #    ####  #####  ####  #####   ####
#      #    #  #  #  #    # ##   #  #   #  #    #   #   #    # #    # #
 ####  #    # #    # #    # # #  # #     # #        #   #    # #    #  ####
     # #####  ###### # ## # #  # # ####### #        #   #    # #####       #
#    # #      #    # ##  ## #   ## #     # #    #   #   #    # #   #  #    #
 ####  #      #    # #    # #    # #     #  ####    #    ####  #    #  ####
*/
static unsigned char countVisibleActorsWithoutProta() {
  unsigned char count;
  unsigned char i;

  count = 0;
  for (i = 0; i < MAX_NUMBER_ACTORS; i++) {
    if (actorList[i].Id != 0 && (actorList[i].StatusFlags & 0x01) != 0 &&
        actorList[i].Id != ACTOR_PROTA_ID &&
        actorList[i].Id != ACTOR_PROTA_BULLSEYE_ID) {
      count++;
    }
  }
  return count;
}

static unsigned char selectPeacefulSpawnActor() {
  switch (rand() % 3) {
  case 0:
    return ACTOR_POLI_ID;
  case 1:
    return ACTOR_MILADY_ID;
  }
  return ACTOR_OLDLADY_ID;
}

static unsigned char selectReducedPolicePeacefulSpawnActor() {
  if ((rand() % 6) == 0) {
    return ACTOR_POLI_ID;
  }
  if ((rand() & 0x01) == 0) {
    return ACTOR_MILADY_ID;
  }
  return ACTOR_OLDLADY_ID;
}

static unsigned char selectReducedPoliceSpawnActor() {
  switch (rand() % 12) {
  case 0:
    return ACTOR_POLI_ID;
  case 1:
  case 2:
    return ACTOR_ENEMY0_ID;
  case 3:
  case 4:
    return ACTOR_ENEMY1_ID;
  case 5:
  case 6:
    return ACTOR_ENEMY2_ID;
  case 7:
  case 8:
    return ACTOR_MILADY_ID;
  }
  return ACTOR_OLDLADY_ID;
}

static unsigned char selectSpawnActor() {
  if (peacefulSpawnTicks > 0) {
    return selectPeacefulSpawnActor();
  }

  if (gameOverFlag == 0 && innocentsKilled > MAX_INNOCENTS_KILLED) {
    if (bossesKilledAtTheMoment >= 5) {
      return selectReducedPolicePeacefulSpawnActor();
    }
    return selectPeacefulSpawnActor();
  }

  if (bossesKilledAtTheMoment >= 5) {
    return selectReducedPoliceSpawnActor();
  }

  return (rand() % 6) + ACTOR_ENEMY0_ID;
}

static void notifyCopSpawnedIfTrustMessagePending(unsigned char actorId) {
  if (actorId == ACTOR_POLI_ID && copsTrustMessagePending != 0) {
    writeOnPrinterArea("COPS TRUST ON   YOU    AGAIN");
    copsTrustMessagePending = 0;
    copsTrustMessageTicks = 0;
  }
}

void spawnActors(unsigned char alwaysSpawn) {
  unsigned char direction, actorIdToSpawn;
  unsigned int i;
  //return;
  direction = ACTOR_LEFT + ((ticks >> 1) & 0x01); // 3 or 4
  i = rand() % 200;
  actorIdToSpawn = selectSpawnActor();

  if (i < 2 &&
      countVisibleActorsWithoutProta() < VISIBLE_RANDOM_SPAWN_LIMIT) {
    if (direction == ACTOR_LEFT) {
      if (currentMapPivot < streetEndPixels - 160 - 32 - 32) {
        if (addActor(actorIdToSpawn, currentMapPivot + 320, ACTOR_Y,
                 direction)==0){
                  updateMasterMapLocationXYAndProtaWorldXY(0);
                  printf("**************************0\n");
                 }
        notifyCopSpawnedIfTrustMessagePending(actorIdToSpawn);
      }
    } else {
      if (currentMapPivot > 64) {
        if (addActor(actorIdToSpawn, currentMapPivot - 0, ACTOR_Y,
                 direction)==0){
                  updateMasterMapLocationXYAndProtaWorldXY(0);
                  printf("**************************1\n");
                 }
        notifyCopSpawnedIfTrustMessagePending(actorIdToSpawn);
      }
    }
  }

  if (alwaysSpawn==0){  // this flag controls if we always spawn or we do it randomly
    if ((rand() % 300)>2){
      return;
    }
  }

  // spawn doctors?
  if (potentiallyCatchable != 255 &&
      actorList[potentiallyCatchable].CaughtByDoctor == DOCTOR_PATIENT_AVAILABLE_TO_BE_SAVED) {
    if ((direction == ACTOR_LEFT) &&
        (currentMapPivot < streetEndPixels - 160 - 32 - 32)) {
      if (addActor(ACTOR_DOCTOR_ID, currentMapPivot + 320, ACTOR_Y, direction)==0){ // if prota or demo main actor, update protaWorldX/Y
         updateMasterMapLocationXYAndProtaWorldXY(0);
         printf("**************************2\n");
      }
    } else if ((direction == ACTOR_RIGHT) && (currentMapPivot > 64)) {
      if (addActor(ACTOR_DOCTOR_ID, currentMapPivot - 0, ACTOR_Y, direction)==0){ // if prota or demo main actor, update protaWorldX/Y
         updateMasterMapLocationXYAndProtaWorldXY(0);
         printf("**************************3\n");
      }
    }
  }
}

void getReadyPrinterForNextOutput() {
  currentPrinterAreaYStep = 0;
  currentPrinterCharacterX = 0;
  currentPrinterTextCharacterToPrintPtr = messageToPrintOutOnPrinter;
  updateRequests &= 0xFFDF; // 1101 1111 forces clean update request bit 5
}

void initPrinterArea() {
  printerAreaBuffer = (unsigned char *)malloc(114 * 38);

  memset(printerAreaBuffer, PRINTER_PAPER_COLOR, 114 * 38);
  queuedPrinterMessagesCount = 0;

  getReadyPrinterForNextOutput();
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 160) + 44,
                                      printerAreaBuffer, 114, 38,
                                      GAME_SCREEN_WIDTH + 64);
}

void writeOnPrinterArea(unsigned char *str) {

  if ((updateRequests & 0x0020) != 0) { // 5th bit
    if (queuedPrinterMessagesCount < 4) {
      strcpy(queuedMessagesToPrintOutOnPrinter[queuedPrinterMessagesCount], str);
      queuedPrinterMessagesCount++;
    }
    return;                             // printer busy
  }
  updateRequests |= 0x0020;                // add request, set bit
  strcpy(messageToPrintOutOnPrinter, str); // store string to print out
}

void updatePrinterAreaIfStillWritting() {
  if ((updateRequests & 0x0020) == 0) { // 5th bit
    return;                             // printer is not in use
  }

  // we need to make room first 7 Y lines
  if (currentPrinterAreaYStep != 7) { // if it's 7 means scrolling up is over
    // move one line up the whole buffer
    memcpy(printerAreaBuffer, printerAreaBuffer + 114,
           114 * 37); // move up everything one line
    memset(printerAreaBuffer + (114 * 37), PRINTER_PAPER_COLOR,
           114); // fills last line with PRINTER_PAPER_COLOR
    currentPrinterAreaYStep++;
  } else { // currentPrinterAreaYStep==7
    if (*currentPrinterTextCharacterToPrintPtr != ' ') {
      paintCharacter6x6AtAddrTransparent(
          printerAreaBuffer + (114 * (37 - 7)) + (currentPrinterCharacterX * 7),
          *currentPrinterTextCharacterToPrintPtr, 114, font6x6);
    }
    currentPrinterCharacterX++;
    currentPrinterTextCharacterToPrintPtr++;

    if (*currentPrinterTextCharacterToPrintPtr == 0) {
      if (queuedPrinterMessagesCount != 0) {
        int queuedMessageIndex;
        strcpy(messageToPrintOutOnPrinter, queuedMessagesToPrintOutOnPrinter[0]);
        for (queuedMessageIndex = 1;
             queuedMessageIndex < queuedPrinterMessagesCount;
             queuedMessageIndex++) {
          strcpy(queuedMessagesToPrintOutOnPrinter[queuedMessageIndex - 1],
                 queuedMessagesToPrintOutOnPrinter[queuedMessageIndex]);
        }
        queuedPrinterMessagesCount--;
        currentPrinterAreaYStep = 0;
        currentPrinterCharacterX = 0;
        currentPrinterTextCharacterToPrintPtr = messageToPrintOutOnPrinter;
      } else {
        getReadyPrinterForNextOutput();
      }
    } else if ((currentPrinterCharacterX % 16) == 0) { // 16 characters max
      currentPrinterAreaYStep = 0;
      currentPrinterCharacterX = 0;
    }
  }

  // paint printerAreaBuffer
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 160) + 45,
                                      printerAreaBuffer, 114, 38,
                                      GAME_SCREEN_WIDTH + 64);

  // printString6x6(frameBufferOnRam + (384 * 160) + 44, "PAPA CRISTOBAL");
}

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
