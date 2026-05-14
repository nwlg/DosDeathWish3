#ifndef MAP_H
#define MAP_H

#include "minimap.h"
#include "street_render.h"


#define MASTER_MAP_WIDTH    24
#define MASTER_MAP_HEIGHT   18
#define MAP_ITEMS_SIZE      (MASTER_MAP_WIDTH * MASTER_MAP_HEIGHT)

#define MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH      26*4   //26=16+8+2 //104
#define MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT     22*4


#define getMasterMapXYOffset(x, y) ((y << 4) + (y << 3) + (x))


extern unsigned char *masterMap;
extern unsigned char *mapItems;

extern unsigned char *mapStreetLeftRightOpen;
extern unsigned char *mapStreetLeftRightClosed;
extern unsigned char *mapStreetCenterOpen;
extern unsigned char *mapStreetCenterClosed;
extern unsigned char *mapStreetDown;

extern unsigned char *mapBathroomCenterClosed;
extern unsigned char *mapBathroomLeftRightClosed;
extern unsigned char *mapBathroomLeftRightOpen;

extern unsigned char *mapSittingroomCenterClosed;
extern unsigned char *mapSittingroomLeftRightClosed;
extern unsigned char *mapSittingroomLeftRightOpen;

extern unsigned char *mapKitchenCenterClosed;
extern unsigned char *mapKitchenLeftRightClosed;
extern unsigned char *mapKitchenLeftRightOpen;

extern unsigned char *doorsGraphics;

void initMapResources();
void resetMapItems();

#endif
