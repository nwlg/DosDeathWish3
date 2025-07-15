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
            break;
    }
}

void chairKillLogic(int i)
{
}

void chairUpdateScenesLogic(int i)
{
}


