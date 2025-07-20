
#include <stdlib.h>
#include "actors.h"


unsigned char actorsSortByStreetX[MAX_NUMBER_ACTORS];

int compare(const void* a, const void* b) {
    unsigned char left = *(const unsigned char*)a;
    unsigned char right = *(const unsigned char*)b;
    // TODO: this makes avoid dead bodies, but we need to start all actors life to 255 at cleanActors()
    if (actorList[left].Life == 0 && actorList[right].Life == 0) {
        return 0;
    }
    if (actorList[left].Life == 0) {
        return 1;
    }
    if (actorList[right].Life == 0) {
        return -1;
    }
    // END TODO:
    // Discard no active actor
    if (actorList[left].Id == 0 && actorList[right].Id == 0) {
        return 0;
    }
    if (actorList[left].Id == 0) {
        return 1;
    }
    if (actorList[right].Id == 0) {
        return -1;
    }
    // Discard no visible actor?
    if (((actorList[left].StatusFlags & 0x01) == 0) && ((actorList[right].StatusFlags & 0x01) == 0)) {
        return 0;
    }
    if ((actorList[left].StatusFlags & 0x01) == 0) {
        return 1;
    }
    if ((actorList[right].StatusFlags & 0x01) == 0) {
        return -1;
    }

    // Ambos habilitados, comparar X
    if (actorList[left].X.Xbytes.X < actorList[right].X.Xbytes.X) {
        return -1;
    }
    if (actorList[left].X.Xbytes.X > actorList[right].X.Xbytes.X) {
        return 1;
    }
    return 0;
}

void initActorsSortByStreetXArray(){
    int i;
    for (i = 0; i < MAX_NUMBER_ACTORS; i++) {
        actorsSortByStreetX[i] = i;
    }
}

void sortAndGetNewActorsSortByStreetX(){
    int i;
    qsort(actorsSortByStreetX, MAX_NUMBER_ACTORS, sizeof(unsigned char), compare);    
    //assign to actors
    i=0;
    while (actorList[actorsSortByStreetX[i]].Id!=0){
         actorList[actorsSortByStreetX[i]].IndexAtActorsSortByStreetX = i;
         i++;
    }
    while (i<MAX_NUMBER_ACTORS) {
        //actorList[actorsSortByStreetX[i]].IndexAtActorsSortByStreetX = 0xFF;
        actorsSortByStreetX[i]=0xFF;
        i++;
    }
}

unsigned short getActorsDistanceAbs(int a, int b){
    if (actorList[a].X.Xbytes.X > actorList[b].X.Xbytes.X) {
        return (unsigned short)(actorList[a].X.Xbytes.X - actorList[b].X.Xbytes.X);
    } else {
        return (unsigned short)(actorList[b].X.Xbytes.X - actorList[a].X.Xbytes.X);
    }
}
