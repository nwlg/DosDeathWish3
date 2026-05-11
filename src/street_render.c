#include "street_render.h"
#include "glmain.h"
#include "map.h"
#include "persistent_actors.h"
#include "video.h"
#include <string.h>

static void drawDoor(unsigned char *destStart, unsigned char locationSubtype) {
  // 24x40
  overwriteBufferWithAnotherBufferExt(
      destStart + (160 - 12) + (24 * BACKGROUNDMAP_MAX_WIDTH),
      doorsGraphics + (24 * 40 * locationSubtype), 24, 40,
      BACKGROUNDMAP_MAX_WIDTH);
}

static void drawIndoorsLeftSide(unsigned char rawMapValue, unsigned char *destStart,
                         unsigned char roomType) {
  if (rawMapValue == 0) { // indoors left open
    switch (roomType) {
    case 1:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart,
                                          mapBathroomLeftRightOpen + 0, 96, 128,
                                          BACKGROUNDMAP_MAX_WIDTH);
      break;
    case 2:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart,
                                          mapSittingroomLeftRightOpen + 0, 96,
                                          128, BACKGROUNDMAP_MAX_WIDTH);
      break;
    case 3:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart,
                                          mapKitchenLeftRightOpen + 0, 96, 128,
                                          BACKGROUNDMAP_MAX_WIDTH);
      break;
    }
  } else {
    // indoors left closed
    switch (roomType) {
    case 1:
      // 96x128
      overwriteBufferWithAnotherBufferExtClipped(
          destStart, mapBathroomLeftRightClosed + 0, 128, 128,
          BACKGROUNDMAP_MAX_WIDTH, 96);
      break;
    case 2:
      // 96x128
      overwriteBufferWithAnotherBufferExtClipped(
          destStart, mapSittingroomLeftRightClosed + 0, 128, 128,
          BACKGROUNDMAP_MAX_WIDTH, 96);
      break;
    case 3:
      // 96x128
      overwriteBufferWithAnotherBufferExtClipped(
          destStart, mapKitchenLeftRightClosed + 0, 128, 128,
          BACKGROUNDMAP_MAX_WIDTH, 96);
      break;
    }
  }
}

// TODO: rawMapValue not in use!!!
static void drawIndoorsCenter(unsigned char rawMapValue, unsigned char *destStart,
                       unsigned char roomType, unsigned char direction,
                       unsigned char locationSubtype,
                       unsigned char doorsFlags) {
  switch (roomType) { // 512x288
  case 1:
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96,
        mapBathroomCenterClosed + (512 * 72 * direction) +
            (128 * locationSubtype),
        512, 72, BACKGROUNDMAP_MAX_WIDTH, 128);
    // add bottom part of bathroom, 2 blocks 
    overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapBathroomLeftRightOpen + (72*96),
        96, 56, BACKGROUNDMAP_MAX_WIDTH);
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96 + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapBathroomLeftRightOpen + (72*96),
        96, 56, BACKGROUNDMAP_MAX_WIDTH, 32);

    break;
  case 2:
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96,
        mapSittingroomCenterClosed + (512 * 72 * direction) +
            (128 * locationSubtype),
        512, 72, BACKGROUNDMAP_MAX_WIDTH, 128);

            // add bottom part of sittingroom, 2 blocks 
    overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapSittingroomLeftRightOpen + (72*96),
        96, 56, BACKGROUNDMAP_MAX_WIDTH);
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96 + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapSittingroomLeftRightOpen + (72*96),
        96, 56, BACKGROUNDMAP_MAX_WIDTH, 32);

    break;
  case 3:
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96,
        mapKitchenCenterClosed + (512 * 72 * direction) +
            (128 * locationSubtype),
        512, 72, BACKGROUNDMAP_MAX_WIDTH, 128);
    // add bottom part of kitchen, 2 blocks 
    overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapKitchenLeftRightOpen + (72*96),
        96, 56, BACKGROUNDMAP_MAX_WIDTH);
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96 + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapKitchenLeftRightOpen + (72*96),
        96, 56, BACKGROUNDMAP_MAX_WIDTH, 32);
    break;
  }

  // door?
  if ((doorsFlags & (0x01 << direction)) !=
      0) { // N-> 0001, E-> 0010, S-> 0100, W-> 1000
    drawDoor(destStart, locationSubtype);
  }
}

static void drawIndoorsRightSide(unsigned char rawMapValue, unsigned char *destStart,
                          unsigned char roomType) {
  if (rawMapValue == 0) { // indoors right open
    switch (roomType)     // TODO: same as drawIndoorsRightSide open!!!!!
    {
    case 1:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                          mapBathroomLeftRightOpen + 0, 96, 128,
                                          BACKGROUNDMAP_MAX_WIDTH);
      break;
    case 2:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                          mapSittingroomLeftRightOpen + 0, 96,
                                          128, BACKGROUNDMAP_MAX_WIDTH);
      break;
    case 3:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                          mapKitchenLeftRightOpen + 0, 96, 128,
                                          BACKGROUNDMAP_MAX_WIDTH);
      break;
    }
  } else {
    // indoors right closed
    switch (roomType) {
    case 1:
      // 96x128
      overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                          mapBathroomLeftRightClosed + 32, 128,
                                          128, BACKGROUNDMAP_MAX_WIDTH);
      break;
    case 2:
      // 96x128
      overwriteBufferWithAnotherBufferExtClipped(
          destStart + 96 + 128, mapSittingroomLeftRightClosed + 32, 128, 128,
          BACKGROUNDMAP_MAX_WIDTH, 96);
      break;
    case 3:
      // 96x128
      overwriteBufferWithAnotherBufferExtClipped(
          destStart + 96 + 128, mapKitchenLeftRightClosed + 32, 128, 128,
          BACKGROUNDMAP_MAX_WIDTH, 96);
      break;
    }
  }
}

static void drawStreetLeftSide(unsigned char rawMapValue, unsigned char *destStart,
                        unsigned char direction) {
  if (rawMapValue == 0) { // street left open
    // mapStreetLeftRightOpen            size 96x64      location left  (0,0)
    overwriteBufferWithAnotherBufferExt(
        destStart, mapStreetLeftRightOpen + (direction * 96 * 64), 96, 64,
        BACKGROUNDMAP_MAX_WIDTH);
    // mapStreetLeftRightOpen y+64       size 96x64      location left  (0,64)
    overwriteBufferWithAnotherBufferExt(destStart +
                                            (64 * BACKGROUNDMAP_MAX_WIDTH),
                                        mapStreetLeftRightOpen + (4 * 96 * 64),
                                        96, 64, BACKGROUNDMAP_MAX_WIDTH);
  } else { // street closed
    // mapStreetLeftRightClosed          size 96x128     location left  (0,0)
    overwriteBufferWithAnotherBufferExtClipped(
        destStart, mapStreetLeftRightClosed + (direction * 128 * 128), 128, 128,
        BACKGROUNDMAP_MAX_WIDTH, 96);
  }
}

static void drawStreetCenter(unsigned char rawMapValue, unsigned char *destStart,
                      unsigned char direction, unsigned char locationSubtype,
                      unsigned char doorsFlags) {
  if (rawMapValue == 0) { // street center open
    // mapStreetCenterOpen              size 128x92     location center(96,0)
    overwriteBufferWithAnotherBufferExt(
        destStart + 96, mapStreetCenterOpen + (direction * 128 * 92), 128, 92,
        BACKGROUNDMAP_MAX_WIDTH);
  } else {
    // mapStreetCenterClosed             size 128x72     location center(96,0)
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96,
        mapStreetCenterClosed + (direction * 128 * 72 * 4) +
            (locationSubtype * 128),
        512, 72, BACKGROUNDMAP_MAX_WIDTH, 128);
    // mapStreetDown                     size 128x9      location center(96,84)
    overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapStreetLeftRightOpen + (96*64*4) + (96*8), 96, 20, BACKGROUNDMAP_MAX_WIDTH);
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 96 + 96 + (72 * BACKGROUNDMAP_MAX_WIDTH),
        mapStreetLeftRightOpen + (96*64*4) + (96*8), 96, 20, BACKGROUNDMAP_MAX_WIDTH,32);

    // door?
    if ((doorsFlags & (0x01 << direction)) !=
        0) { // N-> 0001, E-> 0010, S-> 0100, W-> 1000
      drawDoor(destStart, locationSubtype);
    }
  }
}

static void drawStreetRightSide(unsigned char rawMapValue, unsigned char *destStart,
                         unsigned char direction) {
  if (rawMapValue == 0) { // street right open
    // mapStreetLeftRightOpen            size 96x64      location right  (224,0)
    overwriteBufferWithAnotherBufferExt(
        destStart + 224, mapStreetLeftRightOpen + (direction * 96 * 64), 96, 64,
        BACKGROUNDMAP_MAX_WIDTH);
    // mapStreetLeftRightOpen y+64       size 96x64      location right (224,64)
    overwriteBufferWithAnotherBufferExt(destStart + 224 +
                                            (64 * BACKGROUNDMAP_MAX_WIDTH),
                                        mapStreetLeftRightOpen + (4 * 96 * 64),
                                        96, 64, BACKGROUNDMAP_MAX_WIDTH);
  } else { // street closed
    // mapStreetLeftRightClosed          size 96x128     location right  (224,0)
    // source X +32
    overwriteBufferWithAnotherBufferExtClipped(
        destStart + 224,
        mapStreetLeftRightClosed + (direction * 128 * 128) + 32, 128, 128,
        BACKGROUNDMAP_MAX_WIDTH, 96);
  }
}

static void drawStreetBottomCenter(unsigned char rawMapValue,
                            unsigned char *destStart) {
  
  // draw bottom centre
  overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (92 * BACKGROUNDMAP_MAX_WIDTH),
        mapStreetLeftRightOpen + (4 * 96 * 64) + (28*96),
                                        96, 64-28, BACKGROUNDMAP_MAX_WIDTH);
  overwriteBufferWithAnotherBufferExt(
        destStart + 96+64 + (92 * BACKGROUNDMAP_MAX_WIDTH),
        mapStreetLeftRightOpen + (4 * 96 * 64) + (28*96),
                                        96, 64-28, BACKGROUNDMAP_MAX_WIDTH);                          

  if (rawMapValue == 0) { // street bottom open
    // mapStreetDown              size 128x9      location center(96,118)
    overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (118 * BACKGROUNDMAP_MAX_WIDTH),
        mapStreetDown + (0 * 128 * 9), 128, 9, BACKGROUNDMAP_MAX_WIDTH);
  } else {
    // mapStreetDown                size 128x9      location center(96,118)
    // sourceY+9
    overwriteBufferWithAnotherBufferExt(
        destStart + 96 + (118 * BACKGROUNDMAP_MAX_WIDTH),
        mapStreetDown + (1 * 128 * 9), 128, 9, BACKGROUNDMAP_MAX_WIDTH);
  }
}

static void resolveXYNorth(unsigned char masterMapX, unsigned char masterMapY,
                    unsigned char *destStart, unsigned char streetRoomLimiter) {
  // look left, above ,right and below
  unsigned char roomType =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0xC0) >>
      6; // 0-3
  unsigned char locationSubtype =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x30) >>
      4; // 0-3
  unsigned char doorsFlags =
      masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x0F;
  unsigned char rawMapValue;

  if (roomType == 0) { // street
    // left side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xc0;
    drawStreetLeftSide(rawMapValue, destStart, LOOKAT_NORTH);

    // center top
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xc0;
    drawStreetCenter(rawMapValue, destStart, LOOKAT_NORTH, locationSubtype,
                     doorsFlags);

    // right side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xc0;
    drawStreetRightSide(rawMapValue, destStart, LOOKAT_NORTH);

    // bottom center
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] & 0xc0;
    drawStreetBottomCenter(rawMapValue, destStart);
  } else {
    // indoors
    // left side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsLeftSide(rawMapValue, destStart, roomType);

    // center top
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsCenter(rawMapValue, destStart, roomType, LOOKAT_NORTH,
                      locationSubtype, doorsFlags);

    // right side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsRightSide(rawMapValue, destStart, roomType);
  }

  // draw persistent actors based mapItems
  processPersistentActors(masterMapX, masterMapY, destStart);
}

static void resolveXYSouth(unsigned char masterMapX, unsigned char masterMapY,
                    unsigned char *destStart, unsigned char streetRoomLimiter) {

  // look left, above ,right and below
  unsigned char roomType =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0xC0) >>
      6; // 0-3
  unsigned char locationSubtype =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x30) >>
      4; // 0-3
  unsigned char doorsFlags =
      masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x0F;
  unsigned char rawMapValue;

  if (roomType == 0) { // street
    // left side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xc0;
    drawStreetLeftSide(rawMapValue, destStart, LOOKAT_SOUTH);

    // center top
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] & 0xc0;
    drawStreetCenter(rawMapValue, destStart, LOOKAT_SOUTH, locationSubtype,
                     doorsFlags);

    // right side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xc0;
    drawStreetRightSide(rawMapValue, destStart, LOOKAT_SOUTH);

    // bottom center
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xc0;
    drawStreetBottomCenter(rawMapValue, destStart);
  } else {
    // indoors
    // left side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsLeftSide(rawMapValue, destStart, roomType);

    // center top
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsCenter(rawMapValue, destStart, roomType, LOOKAT_SOUTH,
                      locationSubtype, doorsFlags);

    // right side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsRightSide(rawMapValue, destStart, roomType);
  }
  // draw persistent actors based mapItems
  processPersistentActors(masterMapX, masterMapY, destStart);
}

static void resolveXYEast(unsigned char masterMapX, unsigned char masterMapY,
                   unsigned char *destStart, unsigned char streetRoomLimiter) {

  // look left, above ,right and below
  unsigned char roomType =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0xC0) >>
      6; // 0-3
  unsigned char locationSubtype =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x30) >>
      4; // 0-3
  unsigned char doorsFlags =
      masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x0F;
  unsigned char rawMapValue;

  if (roomType == 0) { // street
    // left side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xc0;
    drawStreetLeftSide(rawMapValue, destStart, LOOKAT_EAST);

    // center top
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xc0;
    drawStreetCenter(rawMapValue, destStart, LOOKAT_EAST, locationSubtype,
                     doorsFlags);

    // right side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] & 0xc0;
    drawStreetRightSide(rawMapValue, destStart, LOOKAT_EAST);

    // bottom center
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xc0;
    drawStreetBottomCenter(rawMapValue, destStart);
  } else {
    // indoors
    // left side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsLeftSide(rawMapValue, destStart, roomType);

    // center top
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsCenter(rawMapValue, destStart, roomType, LOOKAT_EAST,
                      locationSubtype, doorsFlags);

    // right side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsRightSide(rawMapValue, destStart, roomType);
  }
  // draw persistent actors based mapItems
  processPersistentActors(masterMapX, masterMapY, destStart);
}

static void resolveXYWest(unsigned char masterMapX, unsigned char masterMapY,
                   unsigned char *destStart, unsigned char streetRoomLimiter) {
  unsigned char roomType =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0xC0) >>
      6; // 0-3
  unsigned char locationSubtype =
      (masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x30) >>
      4; // 0-3
  unsigned char doorsFlags =
      masterMap[getMasterMapXYOffset(masterMapX, masterMapY)] & 0x0F;
  unsigned char rawMapValue;

  if (roomType == 0) { // street
    // left side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] & 0xc0;
    drawStreetLeftSide(rawMapValue, destStart, LOOKAT_WEST);

    // center top
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xc0;
    drawStreetCenter(rawMapValue, destStart, LOOKAT_WEST, locationSubtype,
                     doorsFlags);

    // right side
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xc0;
    drawStreetRightSide(rawMapValue, destStart, LOOKAT_WEST);

    // bottom center
    rawMapValue =
        masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] & 0xc0;
    drawStreetBottomCenter(rawMapValue, destStart);
  } else {
    // indoors
    // left side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsLeftSide(rawMapValue, destStart, roomType);

    // center top
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;
    drawIndoorsCenter(rawMapValue, destStart, roomType, LOOKAT_WEST,
                      locationSubtype, doorsFlags);

    // right side
    rawMapValue =
        ((masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)] & 0xC0) ==
         streetRoomLimiter)
            ? 0
            : 1;

    drawIndoorsRightSide(rawMapValue, destStart, roomType);
  }
  // draw persistent actors based mapItems
  processPersistentActors(masterMapX, masterMapY, destStart);
}

/*
                    ######                              #####                                   
 ####  ###### ##### #     # ######   ##   #####  #   # #     # ##### #####  ###### ###### ##### 
#    # #        #   #     # #       #  #  #    #  # #  #         #   #    # #      #        #   
#      #####    #   ######  #####  #    # #    #   #    #####    #   #    # #####  #####    #   
#  ### #        #   #   #   #      ###### #    #   #         #   #   #####  #      #        #   
#    # #        #   #    #  #      #    # #    #   #   #     #   #   #   #  #      #        #   
 ####  ######   #   #     # ###### #    # #####    #    #####    #   #    # ###### ######   # 
*/
void getReadyStreet() {
  unsigned char tmpX;
  unsigned char initX;
  unsigned char endX;
  unsigned char tmpY;
  unsigned char initY;
  unsigned char endY;
  unsigned char *destStart;
  unsigned char streetRoomLimiter;

  memset(backgroundMap, 2, 320 * 9 * 128); // pedazo de error por aqui!
  // memset(backgroundMap, 2, 9 * 320 * 200); // ERROR HORROR!!

  streetRoomLimiter =
      masterMap[getMasterMapXYOffset(masterMapLocationX, masterMapLocationY)] &
      0xC0;

  // switch case ??
  if (lookAtDirection == LOOKAT_NORTH) {
    // look for first and last X index

    // look for the first (backwards)
    tmpX = masterMapLocationX - 1;
    while ((masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpX--;
    }
    initX = tmpX + 1;
    streetStart = initX;

    // look for the last (forward)
    tmpX = masterMapLocationX + 1;
    while ((masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpX++;
    }
    endX = tmpX - 1;
    streetEnd = endX;

    destStart = backgroundMap;
    // now from initX to endX resolve paint every single position on
    // backgroundMap
    for (tmpX = initX; tmpX < endX + 1; tmpX++) {
      resolveXYNorth(tmpX, masterMapLocationY, destStart, streetRoomLimiter);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }
  } else if (lookAtDirection == LOOKAT_SOUTH) {
    // look for first and last X index

    // look for the first (forward)
    tmpX = masterMapLocationX + 1;
    while ((masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpX++;
    }
    initX = tmpX - 1;
    streetStart = initX;

    // look for the last (backwards)
    tmpX = masterMapLocationX - 1;
    while ((masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpX--;
    }
    endX = tmpX + 1;
    streetEnd = endX;

    destStart = backgroundMap;
    // now from initX to endX resolve paint every single position on
    // backgroundMap
    for (tmpX = initX; tmpX > endX - 1; tmpX--) {
      resolveXYSouth(tmpX, masterMapLocationY, destStart, streetRoomLimiter);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }
  } else if (lookAtDirection == LOOKAT_EAST) {
    // look for first and last Y index

    // look for the first (backwards)
    tmpY = masterMapLocationY - 1;
    while ((masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpY--;
    }
    initY = tmpY + 1;
    streetEnd = endX;
    streetStart = initY;

    // look for the last (forward)
    tmpY = masterMapLocationY + 1;
    while ((masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpY++;
    }
    endY = tmpY - 1;
    streetEnd = endY;

    destStart = backgroundMap;
    // now from initY to endY resolve paint every single position on
    // backgroundMap
    for (tmpY = initY; tmpY < endY + 1; tmpY++) {
      resolveXYEast(masterMapLocationX, tmpY, destStart, streetRoomLimiter);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }
  } else if (lookAtDirection == LOOKAT_WEST) {
    // look for first and last Y index

    // look for the first (forward)
    tmpY = masterMapLocationY + 1;
    while ((masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpY++;
    }
    initY = tmpY - 1;
    streetStart = initY;

    // look for the last (backwards)
    tmpY = masterMapLocationY - 1;
    while ((masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] & 0xC0) ==
           streetRoomLimiter) {
      tmpY--;
    }
    endY = tmpY + 1;
    streetEnd = endY;

    destStart = backgroundMap;
    // now from initX to endX resolve paint every single position on
    // backgroundMap
    for (tmpY = initY; tmpY > endY - 1; tmpY--) {
      resolveXYWest(masterMapLocationX, tmpY, destStart, streetRoomLimiter);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }
  }
}
