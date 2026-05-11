#ifndef MINIMAP_H
#define MINIMAP_H

void initFirstTimeOnMemoryBitmapMiniMap();
void updateDetailMiniMapOnScreenByLookAtDirection();
void updateProtaBlinkOnMiniMap();
void cleanItemOrBossFromFullMiniMapBitmapItemsAndPersistentActors(int actorIndex);
void updateMinimapLayerItemsAndBosses();
void reverse_memcpy(void *dst, const void *src, unsigned short n);

#endif
