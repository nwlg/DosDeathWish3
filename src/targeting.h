#ifndef TARGETING_H
#define TARGETING_H

unsigned char getNextHittableActorIndex(int actorIndex);
unsigned char getNextHittableActorIndexForBazooka(int actorIndex);
unsigned char
checkHittableActorsAtActorsSortByStreetX(int indexAtActorsSortByStreetX,
                                         int actorIndex);

#endif
