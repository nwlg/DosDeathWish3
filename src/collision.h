#ifndef COLLISION_H
#define COLLISION_H


extern unsigned char actorsSortByStreetX[MAX_NUMBER_ACTORS];

void initActorsSortByStreetXArray();
void sortAndGetNewActorsSortByStreetX();
unsigned short getActorsDistanceAbs(int a, int b);

#endif
