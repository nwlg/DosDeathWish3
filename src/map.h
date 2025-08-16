#ifndef MAP_H
#define MAP_H


#define MASTER_MAP_WIDTH    24
#define MASTER_MAP_HEIGHT   18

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


void initMapResources();
void getReadyStreet();
void initFirstTimeOnMemoryBitmapMiniMap();
int paintItemOrBoss(unsigned char valueItemsMap, unsigned char dx,
                       unsigned char dy);
int paintDoorOnMiniMap(unsigned char doorsFlags, unsigned char dx,
                            unsigned char dy, unsigned char defaultColor, int x, int y);
void updateDetailMiniMapOnScreenByLookAtDirection();
void updateProtaBlinkOnMiniMap();
void cleanItemOrBossFromFullMiniMapBitmapItemsAndPersistentActors(int actorIndex);
void updateMinimapLayerItemsAndBosses();
void reverse_memcpy(void *dst, const void *src, unsigned short n);
void copy_rotated_map_portion_plus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height,int dest_width);
void copy_rotated_map_portion_minus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height, int dest_width);
void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row, unsigned char color);

#endif
