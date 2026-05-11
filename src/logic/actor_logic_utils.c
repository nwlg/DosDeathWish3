#include "actor_logic_utils.h"
#include "doctorl.h"
#include "../actors.h"
#include "../map.h"

void markBreakableActorBroken(int actorIndex, unsigned short brokenSpriteId,
                              unsigned char persistentMapValue) {
  actorList[actorIndex].SpriteId = brokenSpriteId;
  actorList[actorIndex].Life = 0;
  actorList[actorIndex].CaughtByDoctor =
      DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED;
  mapItems[getMasterMapXYOffset(actorList[actorIndex].actorMapX,
                                actorList[actorIndex].actorMapY)] =
      persistentMapValue;
}

void markBreakableActorBrokenByBazooka(int actorIndex,
                                       unsigned char brokenStatus,
                                       unsigned char persistentMapValue) {
  actorList[actorIndex].Status = brokenStatus;
  mapItems[getMasterMapXYOffset(actorList[actorIndex].actorMapX,
                                actorList[actorIndex].actorMapY)] =
      persistentMapValue;
}
