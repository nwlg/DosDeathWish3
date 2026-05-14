#include "map.h"
#include "main.h"
#include <stdlib.h>
#include <string.h>

unsigned char *masterMap;
unsigned char
    *mapItems; // actually permanent actors like items, semibosses, etc
unsigned char *initialMapItems;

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
  mapItems = loadBinaryFile("bin\\map\\itemmap.raw", MAP_ITEMS_SIZE);
  initialMapItems = NULL;
  if (mapItems != NULL) {
    initialMapItems = (unsigned char *)malloc(MAP_ITEMS_SIZE);
  }
  if (mapItems != NULL && initialMapItems != NULL) {
    memcpy(initialMapItems, mapItems, MAP_ITEMS_SIZE);
  }
}

void resetMapItems() {
  if (mapItems != NULL && initialMapItems != NULL) {
    memcpy(mapItems, initialMapItems, MAP_ITEMS_SIZE);
  }
}

////////////
