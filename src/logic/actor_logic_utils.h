#ifndef ACTOR_LOGIC_UTILS_H
#define ACTOR_LOGIC_UTILS_H

void markBreakableActorBroken(int actorIndex, unsigned short brokenSpriteId,
                              unsigned char persistentMapValue);
void markBreakableActorBrokenByBazooka(int actorIndex,
                                       unsigned char brokenStatus,
                                       unsigned char persistentMapValue);

#endif
