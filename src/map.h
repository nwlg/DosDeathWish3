#ifndef MAP_H
#define MAP_H


#define MASTER_MAP_WIDTH    24
#define MASTER_MAP_HEIGHT   18

#define MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH      26*4   //26=16+8+2
#define MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT     22*4


#define getMasterMapXYOffset(x, y) ((y << 4) + (y << 3) + (x))


extern unsigned char *masterMap;
extern unsigned char *mapLeftBlock;
extern unsigned char *mapCentralBlock;
extern unsigned char *mapRightBlock;
extern unsigned char *mapDownBlock;


void initMapResources();
void resolveXYNorth(unsigned char masterMapX, unsigned char masterMapY, unsigned char *destStart);
void getReadyStreet();
void initFirstTimeOnMemoryBitmapMiniMap();
void updateDetailMiniMapOnScreenByLookAtDirection();
void updateProtaBlinkOnMiniMap();

#endif
