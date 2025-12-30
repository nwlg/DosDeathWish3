#include "map.h"
#include "actors.h"
#include "glmain.h"
#include "logic/iteml.h"
#include "main.h"
#include "video.h"
#include <stdio.h>
#include <string.h>

unsigned char *masterMap;
unsigned char
    *mapItems; // actually permanent actors like items, semibosses, etc

unsigned char *mapStreetLeftRightOpen;
unsigned char *mapStreetLeftRightClosed;
unsigned char *mapStreetCenterOpen;
unsigned char *mapStreetCenterClosed;
unsigned char *mapStreetDown;

unsigned char *mapBathroomCenterClosed;
unsigned char *mapBathroomLeftRightClosed;
unsigned char *mapBathroomLeftRightOpen;

unsigned char *mapSittingroomCenterClosed;
unsigned char *mapSittingroomLeftRightClosed;
unsigned char *mapSittingroomLeftRightOpen;

unsigned char *mapKitchenCenterClosed;
unsigned char *mapKitchenLeftRightClosed;
unsigned char *mapKitchenLeftRightOpen;

unsigned char *doorsGraphics; // 24x40

// populates all in memory background graphics
void initMapResources() {
  mapStreetLeftRightOpen = loadBinaryFile("bin\\map\\stlrop.raw", 0);
  mapStreetLeftRightClosed = loadBinaryFile("bin\\map\\stlrcl.raw", 0);
  mapStreetCenterOpen = loadBinaryFile("bin\\map\\stcop.raw", 0);
  mapStreetCenterClosed = loadBinaryFile("bin\\map\\stccl.raw", 0);
  mapStreetDown = loadBinaryFile("bin\\map\\stdo.raw", 0);

  mapBathroomCenterClosed = loadBinaryFile("bin\\map\\baccl.raw", 0);
  mapBathroomLeftRightClosed = loadBinaryFile("bin\\map\\balrcl.raw", 0);
  mapBathroomLeftRightOpen = loadBinaryFile("bin\\map\\balrop.raw", 0);

  mapSittingroomCenterClosed = loadBinaryFile("bin\\map\\siccl.raw", 0);
  mapSittingroomLeftRightClosed = loadBinaryFile("bin\\map\\silrcl.raw", 0);
  mapSittingroomLeftRightOpen = loadBinaryFile("bin\\map\\silrop.raw", 0);

  mapKitchenCenterClosed = loadBinaryFile("bin\\map\\kiccl.raw", 0);
  mapKitchenLeftRightClosed = loadBinaryFile("bin\\map\\kilrcl.raw", 0);
  mapKitchenLeftRightOpen = loadBinaryFile("bin\\map\\kilrop.raw", 0);

  doorsGraphics = loadBinaryFile("bin\\map\\doors.raw", 0);
  mapItems = loadBinaryFile("bin\\map\\itemmap.raw", 0);
}

////////////

void processPersistentActors(unsigned char masterMapX, unsigned char masterMapY,
                             unsigned char *destStart) {
  unsigned char persistentActor;
  unsigned short persistentActorX;
  unsigned char actorId;

  persistentActorX = (destStart - backgroundMap) + (160 - 64);
  persistentActor = mapItems[getMasterMapXYOffset(masterMapX, masterMapY)];
  if (persistentActor == 0) {
    return;
  }

  persistentActor--;
  switch (persistentActor) {
  case ITEMTYPE_BAZOOKA:
  case ITEMTYPE_GUN:
  case ITEMTYPE_MACHINEGUN:
  case ITEMTYPE_SHOTGUN:
  case ITEMTYPE_AIDKIT:
  case ITEMTYPE_PURSE:
  case ITEMTYPE_ARMOR:
  case ITEMTYPE_PLUNGER:
    actorId = addActor(ACTOR_ITEM_ID, persistentActorX, ACTOR_Y + 18,
                       persistentActor);
    break;
  case 8: // neat chair
    actorId = addActor(ACTOR_CHAIR_ID, persistentActorX, ACTOR_Y, 0);
    break;
  case 9: // neat tv
    actorId = addActor(ACTOR_TELE_ID, persistentActorX, ACTOR_Y, 0);
    break;
  case 10: // neat table
    actorId = addActor(ACTOR_TABLE_ID, persistentActorX, ACTOR_Y, 0);
    break;
  case 11: // broken chair
    actorId = addActor(ACTOR_CHAIR_ID, persistentActorX, ACTOR_Y, 0);
    actorList[actorId].Status = 1; // broken chair
    break;
  case 12: // broken tv
    actorId = addActor(ACTOR_TELE_ID, persistentActorX, ACTOR_Y, 0);
    actorList[actorId].Status = 1; // broken chair
    break;
  case 13: // broken table
    actorId = addActor(ACTOR_TABLE_ID, persistentActorX, ACTOR_Y, 0);
    actorList[actorId].Status = 1; // broken chair
    break;
  case 15: // 15+1 neat semiboss
    actorId = addActor(ACTOR_BOSS0_ID, persistentActorX, ACTOR_Y, 0);
    break;

  // TODO: remove on production. This is just for debugging
  default:
    printf("default\n");
    printf("persistentActorX=%u persistentActor=%u masterMapX=%u masterMapY=%u lookAtDirection=%u\n", persistentActorX,
           persistentActor, masterMapX, masterMapY, lookAtDirection);
    getchar();
  }
  actorList[actorId].actorMapX = masterMapX;
  actorList[actorId].actorMapY = masterMapY;
}

void drawDoor(unsigned char *destStart, unsigned char locationSubtype) {
  // 24x40
  overwriteBufferWithAnotherBufferExt(
      destStart + (160 - 12) + (24 * BACKGROUNDMAP_MAX_WIDTH),
      doorsGraphics + (24 * 40 * locationSubtype), 24, 40,
      BACKGROUNDMAP_MAX_WIDTH);
}

void drawIndoorsLeftSide(unsigned char rawMapValue, unsigned char *destStart,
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
void drawIndoorsCenter(unsigned char rawMapValue, unsigned char *destStart,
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

void drawIndoorsRightSide(unsigned char rawMapValue, unsigned char *destStart,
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

void drawStreetLeftSide(unsigned char rawMapValue, unsigned char *destStart,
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

void drawStreetCenter(unsigned char rawMapValue, unsigned char *destStart,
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

void drawStreetRightSide(unsigned char rawMapValue, unsigned char *destStart,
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

void drawStreetBottomCenter(unsigned char rawMapValue,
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

void resolveXYNorth(unsigned char masterMapX, unsigned char masterMapY,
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

void resolveXYSouth(unsigned char masterMapX, unsigned char masterMapY,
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

void resolveXYEast(unsigned char masterMapX, unsigned char masterMapY,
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

void resolveXYWest(unsigned char masterMapX, unsigned char masterMapY,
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

void initFirstTimeOnMemoryBitmapMiniMap() {
  int x, dx;
  int y, dy;
  int u;
  int v;
  unsigned char value;
  unsigned char valueItemsMap;
  unsigned char multicolorValue;
  unsigned char doorsFlags;

  // Clean full on-memory minimap bitmap
  memset(fullMiniMapBitmapOnRam, 0x01,
         MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  memset(fullMiniMapBitmapOnRamMulticolor, 0x01,
         MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  memset(fullMiniMapBitmapItemsAndPersistentActors,
         0x00, // this layer is transparent by default
         MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);

  // reading masterMap (MASTER_MAP_WIDTH*MASTER_MAP_HEIGHT) and writing on
  // fullMiniMapBitmapOnRam (MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
  // MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT)
  for (y = 0; y < MASTER_MAP_HEIGHT; y++) {
    for (x = 0; x < MASTER_MAP_WIDTH; x++) {
      // Obtener el valor del byte en masterMap
      value =
          masterMap[y * MASTER_MAP_WIDTH + x]; // TODO: optimize? probably not
      doorsFlags = value & 0x0F;               // 4 bits for doors flags

      multicolorValue = ((value & 0xc0) >> 6) +
                        COLOR_BASE_MINIMAP_INDOORS;//WHITE_COLOUR; // 0,1,2,3 + WHITE_COLOUR = white r g b

      valueItemsMap = mapItems[y * MASTER_MAP_WIDTH +
                               x]; // 1-8 pickable items, 16 boss alive

      // Copiar ese valor a un bloque de 4x4 en fullMiniMapBitmapOnRam
      for (dy = 0; dy < 4; dy++) {
        for (dx = 0; dx < 4; dx++) {
          u = x * 4 + dx +
              8; // +8 because 2 4x4 blocks right (to center bitmap)
          v = y * 4 + dy + 8; // +8 because 2 4x4 blocks down (to center bitmap)
          fullMiniMapBitmapOnRam[v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH +
                                 u] =
              (value & 0xc0) == 0
                  ? WHITE_COLOUR
                  : paintDoorOnMiniMap(doorsFlags, dx, dy, BLACK_COLOUR, x, y);

          fullMiniMapBitmapOnRamMulticolor
              [v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + u] =
                  (value & 0xc0) == 0
                      ? WHITE_COLOUR
                      : paintDoorOnMiniMap(doorsFlags, dx, dy, multicolorValue,
                                           x, y);

          fullMiniMapBitmapItemsAndPersistentActors
              [v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + u] = paintItemOrBoss(
                  valueItemsMap, dx, dy); // 1-8 pickable items, 16 boss alive
        }
      }
    }
  }
}

int paintItemOrBoss(unsigned char valueItemsMap, unsigned char dx,
                    unsigned char dy) {

  if (valueItemsMap > 0 && valueItemsMap < 9 && (dx == 1 || dx == 2) &&
      (dy == 1 || dy == 2)) {
    return YELLOW_COLOUR; // 1-8 pickable items
  }
  if (valueItemsMap == 16 && (dx == 1 || dx == 2) && (dy == 1 || dy == 2)) {
    return PURPLE_COLOUR; // 16 boss alive
  }
  return 0; // no item or boss,  transparent
}

int paintDoorOnMiniMap(unsigned char doorsFlags, unsigned char dx,
                       unsigned char dy, unsigned char defaultColor, int x,
                       int y) {

  // if defautColor is BLACK_COLOUR means we are painting minimap Exterior (from
  // street POV)
  //  we don't want to paint interior doors!!!

  // North Door
  if ((doorsFlags & 0x01) != 0 && dy == 0 && (dx == 1 || dx == 2)) {
    // return ORANGE_COLOUR; // North Door
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y - 1) * MASTER_MAP_WIDTH) + x]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }
  // South Door
  if ((doorsFlags & 0x04) != 0 && dy == 3 && (dx == 1 || dx == 2)) {
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y + 1) * MASTER_MAP_WIDTH) + x]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }
  // East Door
  if ((doorsFlags & 0x02) != 0 && (dy == 1 || dy == 2) && (dx == 3)) {
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y)*MASTER_MAP_WIDTH) + x + 1]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }
  // West Door
  if ((doorsFlags & 0x08) != 0 && (dy == 1 || dy == 2) && (dx == 0)) {
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y)*MASTER_MAP_WIDTH) + x - 1]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }

  ////////////////////////////////////////////////////////////////////************************************************************** */
  if (y==0 || x>20 || y>16 || x==0){
    return BLACK_COLOUR; // no door, but we are on the left side of the map
  } else {
    return defaultColor; // no door
  }
}

void updateDetailMiniMapOnScreenByLookAtDirection() {

  unsigned char *whatMiniMapBitmap;

  whatMiniMapBitmap =
      (masterMap[getMasterMapXYOffset(masterMapLocationX, masterMapLocationY)] &
       0xc0) == 0
          ? fullMiniMapBitmapOnRam
          : fullMiniMapBitmapOnRamMulticolor; // use street or indoors MiniMap

  // 7 by 7 positions from the map
  // onmemory mini map bitmap is 7*4 x 7*4  28x28 portion
  // based on masterMapLocationX & masterMapLocationY
  switch (lookAtDirection) {
  case LOOKAT_NORTH:
    // the two +8 offsets are because map has 2 rows/columns extra
    // up,down,left,right
    overwriteBufferWithAnotherBufferExtClipped(
        frameBufferOnRam + 32 + (160 - 14) + (384 * 150),
        whatMiniMapBitmap +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, GAME_SCREEN_WIDTH + 64,
        7 * 4);
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    overwriteBufferWithAnotherBufferExtClipped(
        onScreenMiniMapBitmapItemsAndBossesSprite,
        fullMiniMapBitmapItemsAndPersistentActors +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, 7 * 4, 7 * 4);

    break;
  case LOOKAT_EAST:
    copy_rotated_map_portion_plus90(
        frameBufferOnRam, whatMiniMapBitmap, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 32 + 160 - 14, 150, 4 * 7, 4 * 7, (320 + 64));
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    copy_rotated_map_portion_plus90(
        onScreenMiniMapBitmapItemsAndBossesSprite, fullMiniMapBitmapItemsAndPersistentActors, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 0, 0, 4 * 7, 4 * 7, 4*7);
    break;
  case LOOKAT_SOUTH:
    // the two +8 offsets are because map has 2 rows/columns extra
    // up,down,left,right
    overwriteBufferWithAnotherBufferExtClippedReverse(
        frameBufferOnRam + 32 + (160 - 14) + (384 * 150),
        whatMiniMapBitmap +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, GAME_SCREEN_WIDTH + 64,
        7 * 4);
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    overwriteBufferWithAnotherBufferExtClippedReverse(
        onScreenMiniMapBitmapItemsAndBossesSprite,
        fullMiniMapBitmapItemsAndPersistentActors +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
            MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, 7 * 4, 7 * 4);
    break;
  case LOOKAT_WEST:
    copy_rotated_map_portion_minus90(
        frameBufferOnRam, whatMiniMapBitmap, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 32 + 160 - 14, 150, 4 * 7, 4 * 7, (320 + 64));
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    copy_rotated_map_portion_minus90(
        onScreenMiniMapBitmapItemsAndBossesSprite, fullMiniMapBitmapItemsAndPersistentActors, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 0, 0, 4 * 7, 4 * 7, 4*7);
    break;
  }
}

// This is based on masterMapLocationX,masterMapLocationY
// removes item or boss from fullMiniMapBitmapItemsAndPersistentActors
void cleanItemOrBossFromFullMiniMapBitmapItemsAndPersistentActors(int actorIndex){
  int offset;
  offset = (((actorList[actorIndex].actorMapY<< 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
                                           (actorList[actorIndex].actorMapX<<2) + 8 + MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + 1;

  fullMiniMapBitmapItemsAndPersistentActors[offset] = 0; // transparent
  fullMiniMapBitmapItemsAndPersistentActors[offset+1] = 0; // transparent
  fullMiniMapBitmapItemsAndPersistentActors[offset+MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH] = 0; // transparent
  fullMiniMapBitmapItemsAndPersistentActors[offset+MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH+1] = 0; // transparent

}



void updateProtaBlinkOnMiniMap() {
  unsigned char onColor;

  //take color from minimap
  onColor = *(fullMiniMapBitmapOnRamMulticolor +
            ((((masterMapLocationY) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX) << 2) + 8);


  if (minimapLayersStatus & 0x01) { // 0
    paint4x4SquareAtMiniMapXY(3, 3, onColor);
  } else {
    paint4x4SquareAtMiniMapXY(3, 3, GREEN_COLOUR);
  }
  // turn status
  minimapLayersStatus = (minimapLayersStatus & 0xFE) |
                        (!(minimapLayersStatus & 0x01)); // oposite b0
}

void updateMinimapLayerItemsAndBosses() {
  // dump onScreenMiniMapBitmapItemsAndBossesSprite Sprite on the screen
  // location where minimap detail is displayed
  if ((minimapLayersStatus & 0x01)!=0) {
    blitSpriteOnBuffer(frameBufferOnRam,
                       onScreenMiniMapBitmapItemsAndBossesSprite, 32 + 146, 150,
                       7 * 4, 7 * 4);
  } else {
    updateDetailMiniMapOnScreenByLookAtDirection(); //repaint minimap without items & bosses
  }
}

void copy_rotated_map_portion_plus90(unsigned char *dest, unsigned char *src,
                                     int src_x, int src_y, int dest_x,
                                     int dest_y, int copy_width,
                                     int copy_height, int dest_width) {
  int y, x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x = src_x + 8;
  src_y = src_y + 8;
  for (x = src_x + copy_width - 1; x >= src_x; x--) {
    for (y = src_y; y < src_y + copy_height; y++) {
      dest[(dest_pixel_y * dest_width) + dest_pixel_x] =
          src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
      dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}

void copy_rotated_map_portion_minus90(unsigned char *dest, unsigned char *src,
                                      int src_x, int src_y, int dest_x,
                                      int dest_y, int copy_width,
                                      int copy_height, int dest_width) {
  int y, x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x = src_x + 8;
  src_y = src_y + 8;
  for (x = src_x; x < src_x + copy_width; x++) {
    for (y = src_y + copy_height - 1; y >= src_y; y--) {
      dest[(dest_pixel_y * dest_width) + dest_pixel_x] =
          src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
      dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}

// Función para copiar n bytes desde src (en orden inverso) a dst (en orden
// ascendente)
void reverse_memcpy(void *dst, const void *src, unsigned short n) {
  unsigned short i;

  unsigned char *d = (unsigned char *)dst;             // Puntero al destino
  const unsigned char *s = (const unsigned char *)src; // Puntero al origen
  s += n - 1;                                          // Mover src al final

  for (i = 0; i < n; i++) {
    d[i] = s[-i]; // Copiar desde el final de src hacia atrás
  }
}

void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row,
                               unsigned char color) {
  int x, y;

  unsigned char *ptr = frameBufferOnRam + 32 + (160 - 14) + (384 * 150) +
                       row * 4 * 384 + column * 4;
  memset(ptr, color, 4);
  ptr = ptr + 384;
  memset(ptr, color, 4);
  ptr = ptr + 384;
  memset(ptr, color, 4);
  ptr = ptr + 384;
  memset(ptr, color, 4);
}
