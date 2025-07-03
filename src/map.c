#include "map.h"
#include "main.h"
#include "glmain.h"
#include "video.h"
#include <string.h>

unsigned char *masterMap;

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


// populates all in memory background graphics
void initMapResources() {
    mapStreetLeftRightOpen = loadBinaryFile("bin\\map\\stlrop.raw",0);
    mapStreetLeftRightClosed = loadBinaryFile("bin\\map\\stlrcl.raw",0);
    mapStreetCenterOpen = loadBinaryFile("bin\\map\\stcop.raw",0);
    mapStreetCenterClosed = loadBinaryFile("bin\\map\\stccl.raw",0);
    mapStreetDown = loadBinaryFile("bin\\map\\stdo.raw",0);

    mapBathroomCenterClosed = loadBinaryFile("bin\\map\\baccl.raw",0);
    mapBathroomLeftRightClosed = loadBinaryFile("bin\\map\\balrcl.raw",0);
    mapBathroomLeftRightOpen = loadBinaryFile("bin\\map\\balrop.raw",0);

    mapSittingroomCenterClosed = loadBinaryFile("bin\\map\\siccl.raw",0);
    mapSittingroomLeftRightClosed = loadBinaryFile("bin\\map\\silrcl.raw",0);
    mapSittingroomLeftRightOpen = loadBinaryFile("bin\\map\\silrop.raw",0);

    mapKitchenCenterClosed = loadBinaryFile("bin\\map\\kiccl.raw",0);
    mapKitchenLeftRightClosed = loadBinaryFile("bin\\map\\kilrcl.raw",0);
    mapKitchenLeftRightOpen = loadBinaryFile("bin\\map\\kilrop.raw",0);
}

void resolveXYNorth(unsigned char masterMapX, unsigned char masterMapY,
                    unsigned char *destStart) {
  // look left, down, above and right
  unsigned char locationSubtype = (masterMap[getMasterMapXYOffset(masterMapLocationX, masterMapLocationY)] && 0x30) >> 4; //0-3
  unsigned char rawMapValue;

  rawMapValue = masterMap[getMasterMapXYOffset(masterMapX - 1, masterMapY)] && 0xc0;
  // left side
  if (rawMapValue==0) { //street left open
    //mapStreetLeftRightOpen            size 96x64      location left  (0,0)
    overwriteBufferWithAnotherBufferExt(destStart, mapStreetLeftRightOpen + (0*96*64), 96,
                                         64, BACKGROUNDMAP_MAX_WIDTH);
    //mapStreetLeftRightOpen y+64       size 96x64      location left  (0,64)
    overwriteBufferWithAnotherBufferExt(destStart + (64*BACKGROUNDMAP_MAX_WIDTH), mapStreetLeftRightOpen + (4*96*64), 96,
                                         64, BACKGROUNDMAP_MAX_WIDTH);
  } else {  //street closed
    //mapStreetLeftRightClosed          size 96x128     location left  (0,0)
    overwriteBufferWithAnotherBufferExtClipped(destStart, mapStreetLeftRightClosed + (0*128*128), 128,
                                         128, BACKGROUNDMAP_MAX_WIDTH, 96);
  }

  // center top
  rawMapValue = masterMap[getMasterMapXYOffset(masterMapX, masterMapY-1)] && 0xc0;
  if (rawMapValue==0) { //street center open
    // mapStreetCenterOpen              size 128x92     location center(96,0)
    overwriteBufferWithAnotherBufferExt(destStart + 96, mapStreetCenterOpen + (0*128*92), 128,
                                                92, BACKGROUNDMAP_MAX_WIDTH);
  } else {
    //mapStreetCenterClosed             size 128x72     location center(96,0) 
    overwriteBufferWithAnotherBufferExtClipped(destStart + 96, mapStreetCenterClosed + (locationSubtype*128), 512,
                                                72, BACKGROUNDMAP_MAX_WIDTH,128);    
    //mapStreetDown                     size 128x9      location center(96,84)      sourceY+9   
    overwriteBufferWithAnotherBufferExt(destStart + 96 + (84*BACKGROUNDMAP_MAX_WIDTH), mapStreetDown + (1*128*9), 128,
                                                9, BACKGROUNDMAP_MAX_WIDTH);
  }

  // right side
  rawMapValue = masterMap[getMasterMapXYOffset(masterMapX + 1, masterMapY)] && 0xc0;
  if (rawMapValue==0) { //street right open
    //mapStreetLeftRightOpen            size 96x64      location right  (224,0)
    overwriteBufferWithAnotherBufferExt(destStart + 224, mapStreetLeftRightOpen + (0*96*64), 96,
                                         64, BACKGROUNDMAP_MAX_WIDTH);
    //mapStreetLeftRightOpen y+64       size 96x64      location right  (224,64)
    overwriteBufferWithAnotherBufferExt(destStart + 224 + (64*BACKGROUNDMAP_MAX_WIDTH), mapStreetLeftRightOpen + (4*96*64), 96,
                                         64, BACKGROUNDMAP_MAX_WIDTH);
  } else {  //street closed
    //mapStreetLeftRightClosed          size 96x128     location right  (224,0)     source X +32
    overwriteBufferWithAnotherBufferExtClipped(destStart + 224, mapStreetLeftRightClosed + (0*128*128) + 32, 128,
                                         128, BACKGROUNDMAP_MAX_WIDTH, 96);
  }

  // bottom center
  rawMapValue = masterMap[getMasterMapXYOffset(masterMapX, masterMapY + 1)] && 0xc0;
  if (rawMapValue==0) { //street bottom open
    // mapStreetDown              size 128x9      location center(96,118)
    overwriteBufferWithAnotherBufferExt(destStart + 96 + (118*BACKGROUNDMAP_MAX_WIDTH), mapStreetDown + (0*128*9), 128,
                                                9, BACKGROUNDMAP_MAX_WIDTH);
  } else {
    //mapStreetDown                size 128x9      location center(96,118)  sourceY+9   
    overwriteBufferWithAnotherBufferExt(destStart + 96 + (118*BACKGROUNDMAP_MAX_WIDTH), mapStreetDown + (1*128*9), 128,
                                                9, BACKGROUNDMAP_MAX_WIDTH);
  }
}

void resolveXYSouth(unsigned char masterMapX, unsigned char masterMapY,
                    unsigned char *destStart) {/*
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
  }*/
}

void resolveXYEast(unsigned char masterMapX, unsigned char masterMapY,
                   unsigned char *destStart) {/*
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
  }*/
}

void resolveXYWest(unsigned char masterMapX, unsigned char masterMapY,
                   unsigned char *destStart) {/*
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
  }*/
}

void getReadyStreet() {
  unsigned char tmpX;
  unsigned char initX;
  unsigned char endX;
  unsigned char tmpY;
  unsigned char initY;
  unsigned char endY;
  unsigned char *destStart;


  if ((masterMap[getMasterMapXYOffset(masterMapLocationX, masterMapLocationY)] && 0xC0)!=0 ) { //no street?
    return;
  }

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


void copy_rotated_map_portion_plus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height){
  int y,x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x=src_x+8;
  src_y=src_y+8;
  for (x = src_x + copy_width - 1; x >= src_x; x--) {
    for (y = src_y; y < src_y + copy_height;y++) {
          dest[dest_pixel_y * (320+64) + dest_pixel_x] = src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
          dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}


void copy_rotated_map_portion_minus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height){
  int y,x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x=src_x+8;
  src_y=src_y+8;
  for (x = src_x; x < src_x + copy_width; x++) {
    for (y = src_y + copy_height - 1; y >= src_y ;y--) {
          dest[dest_pixel_y * (320+64) + dest_pixel_x] = src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
          dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}



// Función para copiar n bytes desde src (en orden inverso) a dst (en orden ascendente)
void reverse_memcpy(void *dst, const void *src, unsigned short n) {
    unsigned short i;

    unsigned char *d = (unsigned char *)dst;           // Puntero al destino
    const unsigned char *s = (const unsigned char *)src; // Puntero al origen
    s += n - 1;                                       // Mover src al final

    for (i = 0; i < n; i++) {
        d[i] = s[-i]; // Copiar desde el final de src hacia atrás
    }
}


void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row, unsigned char color){
  int x,y;
  
  unsigned char *ptr = frameBufferOnRam+32+(160 - 14)+(384*150) + row*4*384 + column*4;
  memset(ptr, color, 4);
  ptr=ptr+384;
  memset(ptr, color, 4);
  ptr=ptr+384;
  memset(ptr, color, 4);
  ptr=ptr+384;
  memset(ptr, color, 4);
}

