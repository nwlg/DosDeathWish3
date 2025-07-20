#include "tablel.h"
#include "../actors.h"

void tableLogicInit(int i)
{

    actorList[i].Status = STATUS_TABLE_NEW;
    actorList[i].SpriteId = TABLE_NEW_0;
}

void tableLogicUpdate(int i)
{

    switch (actorList[i].Status)
    {
        case STATUS_TABLE_NEW:

            break;

        case STATUS_TABLE_BROKEN:

            actorList[i].SpriteId = TABLE_BROKEN_0;
            actorList[i].Life = 0;
            actorList[i].CaughtByDoctor = 1;        //We prevent it from being collected by the doctor when destroyed
            break;

        case STATUS_TABLE_BROKEN_BAZOOKA:
            actorList[i].Status = STATUS_TABLE_BROKEN; 
            break;
    }
}

void tableKillLogic(int i)
{
}

void tableUpdateScenesLogic(int i)
{
}


