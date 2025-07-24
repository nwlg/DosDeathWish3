#include "chairl.h"
#include "../actors.h"

void chairLogicInit(int i)
{

    actorList[i].Status = STATUS_CHAIR_NEW;
    actorList[i].SpriteId = CHAIR_NEW_0;
}

void chairLogicUpdate(int i)
{

    switch (actorList[i].Status)
    {
        case STATUS_CHAIR_NEW:

            break;

        case STATUS_CHAIR_BROKEN:

            actorList[i].SpriteId = CHAIR_BROKEN_0;
            actorList[i].Life = 0;
            actorList[i].CaughtByDoctor = 1;
            break;

        case STATUS_CHAIR_BROKEN_BAZOOKA:
            actorList[i].Status = STATUS_CHAIR_BROKEN; 
            break;
    }
}

void chairKillLogic(int i)
{
}

void chairUpdateScenesLogic(int i)
{
}


