
#include <stdlib.h>
#include "actors.h"


unsigned char actorsSortByStreetX[MAX_NUMBER_ACTORS];

int compare(const void* a, const void* b) {
    int left = *(const int*)a;
    int right = *(const int*)b;
    if (actorList[left].Id==0) {
        return 1;
    }
    if (actorList[left].X.Xbytes.X<actorList[right].X.Xbytes.X) {
        return -1;
    }
    if (actorList[left].X.Xbytes.X>actorList[right].X.Xbytes.X) {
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
        qsort(actorsSortByStreetX, MAX_NUMBER_ACTORS, sizeof(unsigned short), compare);
}
