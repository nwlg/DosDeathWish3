#include "telel.h"
#include "../actors.h"

void teleLogicInit(int i)
{

    actorList[i].Status = STATUS_TELE_NEW;
    actorList[i].SpriteId = TELE_NEW_0;
}

void teleLogicUpdate(int i)
{

    switch (actorList[i].Status)
    {
        case STATUS_TELE_NEW:

            break;

        case STATUS_TELE_BROKEN:

            actorList[i].SpriteId = TELE_BROKEN_0;
            break;
    }
}

void teleKillLogic(int i)
{
}

void teleUpdateScenesLogic(int i)
{
}


