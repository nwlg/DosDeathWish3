#include "exploding.h"
#include "../actors.h"
#include <stdio.h>
#include <stdlib.h>

void explodingLogicInit(int i) {
  actorList[i].Life =
      0; // no life, doctor or sorting won't take it into account
  actorList[i].Moving = 0; // TODO: maybe remove
  actorList[i].Direction = actorList[i].Parameter0;
  actorList[i].Counter0 = EXPLODING_FRAMES * 2;
  actorList[i].Counter1 = EXPLODING_FRAMES_ASHES;
  actorList[i].Status = STATUS_EXPLODING_0;
  actorList[i].SpriteId = actorList[i].Direction == ACTOR_RIGHT
                              ? ACTOR_EXPLOSION_DYING_RIGHT_0
                              : ACTOR_EXPLOSION_DYING_LEFT_0;
}

void explodingLogicUpdate(int i) {
  actorList[i].Counter0--;
  if (actorList[i].Counter0 == 0) { // Reset?
    actorList[i].Status++;
    actorList[i].SpriteId++;
    actorList[i].Counter0 = EXPLODING_FRAMES * 2;

    if (actorList[i].Status == STATUS_EXPLODING_7) {
      actorList[i].Counter1--;
      if (actorList[i].Counter1 == 0) {
        actorList[i].Id = 0; // kill actor
      } else {
        actorList[i].Status = STATUS_EXPLODING_5;
        actorList[i].SpriteId = actorList[i].SpriteId - 3;
      }
    }
  }
}

void explodingKillLogic(int i) {}

void explodingUpdateScenesLogic(int i) {}
