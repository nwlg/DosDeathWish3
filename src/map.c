#include "map.h"
#include "glmain.h"
#include "video.h"
#include <string.h>

unsigned char *masterMap;
unsigned char *mapLeftBlock;
unsigned char *mapCentralBlock;
unsigned char *mapRightBlock;
unsigned char *mapDownBlock;

// populates mapLeftBlock, mapCentralBlock & mapRightBlock
void initMapResources() {
  mapLeftBlock = loadBinaryFile("bin\\map\\left.raw", 2 * 96 * 128);
  mapCentralBlock = loadBinaryFile("bin\\map\\center.raw", 2 * 128 * 104);
  mapRightBlock = loadBinaryFile("bin\\map\\right.raw", 2 * 96 * 128);
  mapDownBlock = loadBinaryFile("bin\\map\\down.raw", 2 * 128 * 24);
}

void resolveXYNorth(unsigned char masterMapX, unsigned char masterMapY,
                    unsigned char *destStart) {
  // look left, down, above and right
  switch (masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + 0, 96,
                                        128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + (96 * 128),
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96, mapDownBlock + 0, 128,
        24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96,
        mapDownBlock + (128 * 24), 128, 24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96, mapCentralBlock + 0,
                                        128, 104, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96,
                                        mapCentralBlock + (128 * 104), 128, 104,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128, mapRightBlock + 0,
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                        mapRightBlock + (96 * 128), 96, 128 - 1,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }
}

void resolveXYSouth(unsigned char masterMapX, unsigned char masterMapY,
                    unsigned char *destStart) {
  // look left, down, above and right
  switch (masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + 0, 96,
                                        128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + (96 * 128),
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96, mapDownBlock + 0, 128,
        24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96,
        mapDownBlock + (128 * 24), 128, 24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96, mapCentralBlock + 0,
                                        128, 104, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96,
                                        mapCentralBlock + (128 * 104), 128, 104,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128, mapRightBlock + 0,
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                        mapRightBlock + (96 * 128), 96, 128 - 1,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }
}

void resolveXYEast(unsigned char masterMapX, unsigned char masterMapY,
                   unsigned char *destStart) {
  // look left, down, above and right
  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + 0, 96,
                                        128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + (96 * 128),
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96, mapDownBlock + 0, 128,
        24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96,
        mapDownBlock + (128 * 24), 128, 24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96, mapCentralBlock + 0,
                                        128, 104, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96,
                                        mapCentralBlock + (128 * 104), 128, 104,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }
  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128, mapRightBlock + 0,
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                        mapRightBlock + (96 * 128), 96, 128 - 1,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }
}

void resolveXYWest(unsigned char masterMapX, unsigned char masterMapY,
                   unsigned char *destStart) {
  // look left, down, above and right
  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + 0, 96,
                                        128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart, mapLeftBlock + (96 * 128),
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96, mapDownBlock + 0, 128,
        24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(
        destStart + (104 * BACKGROUNDMAP_MAX_WIDTH) + 96,
        mapDownBlock + (128 * 24), 128, 24 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  }

  switch (masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96, mapCentralBlock + 0,
                                        128, 104, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96,
                                        mapCentralBlock + (128 * 104), 128, 104,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }
  switch (masterMap[getMasterMapXYOffset(masterMapX, masterMapY - 1)]) {
  case 0:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128, mapRightBlock + 0,
                                        96, 128 - 1, BACKGROUNDMAP_MAX_WIDTH);
    break;
  case 1:
    overwriteBufferWithAnotherBufferExt(destStart + 96 + 128,
                                        mapRightBlock + (96 * 128), 96, 128 - 1,
                                        BACKGROUNDMAP_MAX_WIDTH);
    break;
  }
}

void getReadyStreet() {
  unsigned char tmpX;
  unsigned char initX;
  unsigned char endX;
  unsigned char tmpY;
  unsigned char initY;
  unsigned char endY;
  unsigned char *destStart;

  memset(backgroundMap, 2, 9 * 320 * 200);
  // switch case ??
  if (lookAtDirection == LOOKAT_NORTH) {
    // look for first and last X index

    // look for the first (backwards)
    tmpX = masterMapLocationX - 1;
    while (masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] == 0) {
      tmpX--;
    }
    initX = tmpX + 1;
    streetStart = initX;

    // look for the last (forward)
    tmpX = masterMapLocationX + 1;
    while (masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] == 0) {
      tmpX++;
    }
    endX = tmpX - 1;
    streetEnd = endX;

    destStart = backgroundMap;
    // now from initX to endX resolve paint every single position on
    // backgroundMap
    for (tmpX = initX; tmpX < endX + 1; tmpX++) {
      resolveXYNorth(tmpX, masterMapLocationY, destStart);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }

  } else if (lookAtDirection == LOOKAT_SOUTH) {
    // look for first and last X index

    // look for the first (forward)
    tmpX = masterMapLocationX + 1;
    while (masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] == 0) {
      tmpX++;
    }
    initX = tmpX - 1;
    streetStart = initX;

    // look for the last (backwards)
    tmpX = masterMapLocationX - 1;
    while (masterMap[getMasterMapXYOffset(tmpX, masterMapLocationY)] == 0) {
      tmpX--;
    }
    endX = tmpX + 1;
    streetEnd = endX;

    destStart = backgroundMap;
    // now from initX to endX resolve paint every single position on
    // backgroundMap
    for (tmpX = initX; tmpX > endX - 1; tmpX--) {
      resolveXYSouth(tmpX, masterMapLocationY, destStart);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }
  } else if (lookAtDirection == LOOKAT_EAST) {
    // look for first and last Y index

    // look for the first (backwards)
    tmpY = masterMapLocationY - 1;
    while (masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] == 0) {
      tmpY--;
    }
    initY = tmpY + 1;
    streetEnd = endX;
    streetStart = initY;

    // look for the last (forward)
    tmpY = masterMapLocationY + 1;
    while (masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] == 0) {
      tmpY++;
    }
    endY = tmpY - 1;
    streetEnd = endY;

    destStart = backgroundMap;
    // now from initY to endY resolve paint every single position on
    // backgroundMap
    for (tmpY = initY; tmpY < endY + 1; tmpY++) {
      resolveXYEast(masterMapLocationX, tmpY, destStart);
      destStart = destStart + 320; // next subscreen (position on masterMap)
    }

  } else if (lookAtDirection == LOOKAT_WEST) {
    // look for first and last Y index

    // look for the first (forward)
    tmpY = masterMapLocationY + 1;
    while (masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] == 0) {
      tmpY++;
    }
    initY = tmpY - 1;
    streetStart = initY;

    // look for the last (backwards)
    tmpY = masterMapLocationY - 1;
    while (masterMap[getMasterMapXYOffset(masterMapLocationX, tmpY)] == 0) {
      tmpY--;
    }
    endY = tmpY + 1;
    streetEnd = endY;

    destStart = backgroundMap;
    // now from initX to endX resolve paint every single position on
    // backgroundMap
    for (tmpY = initY; tmpY > endY - 1; tmpY--) {
      resolveXYWest(masterMapLocationX, tmpY, destStart);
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

  // Clean full on-memory minimap bitmap
  memset(fullMiniMapBitmapOnRam, 0x01,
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

      // Copiar ese valor a un bloque de 4x4 en fullMiniMapBitmapOnRam
      for (dy = 0; dy < 4; dy++) {
        for (dx = 0; dx < 4; dx++) {
          u = x * 4 + dx +
              8; // +8 because 2 4x4 blocks right (to center bitmap)
          v = y * 4 + dy + 8; // +8 because 2 4x4 blocks down (to center bitmap)
          fullMiniMapBitmapOnRam[v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH +
                                 u] =
              value == 0 ? 2 : 1; // TODO: optimize? probably not
                                  //  2 or 1 are colours
        }
      }
    }
  }
}

void updateDetailMiniMapOnScreenByLookAtDirection() {
  // 7 by 7 positions from the map
  // onmemory mini map bitmap is 7*4 x 7*4  28x28 portion
  // based on masterMapLocationX & masterMapLocationY
  switch (lookAtDirection) {
  case LOOKAT_NORTH:
    // the two +8 offsets are because map has 2 rows/columns extra
    // up,down,left,right
    overwriteBufferWithAnotherBufferExtClipped(
        frameBufferOnRam + 32 + (160 - 14) + (384 * 150),
        fullMiniMapBitmapOnRam +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, GAME_SCREEN_WIDTH + 64,
        7 * 4);
    break;
  case LOOKAT_EAST:
    copy_rotated_map_portion_plus90(
        frameBufferOnRam, fullMiniMapBitmapOnRam, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 32 + 160 - 14, 150, 4 * 7, 4 * 7);
    break;
  case LOOKAT_SOUTH:
    // the two +8 offsets are because map has 2 rows/columns extra
    // up,down,left,right
    overwriteBufferWithAnotherBufferExtClippedReverse(
        frameBufferOnRam + 32 + (160 - 14) + (384 * 150),
        fullMiniMapBitmapOnRam +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, GAME_SCREEN_WIDTH + 64,
        7 * 4);
    break;
  case LOOKAT_WEST:
    copy_rotated_map_portion_minus90(
        frameBufferOnRam, fullMiniMapBitmapOnRam, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 32 + 160 - 14, 150, 4 * 7, 4 * 7);
    break;
  }
}

void updateProtaBlinkOnMiniMap() {
  if (minimapLayersStatus & 0x01) { // 0
    paint4x4SquareAtMiniMapXY(3, 3, 2);
  } else {
    paint4x4SquareAtMiniMapXY(3, 3, 255);
  }
  // turn status
  minimapLayersStatus = (minimapLayersStatus & 0xFE) |
                        (!(minimapLayersStatus & 0x01)); // oposite b0
}
