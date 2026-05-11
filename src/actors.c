#include "actors.h"
#include "glmain.h"
#include "video.h"
#include "logic/doctorl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const unsigned char COUNTER_DESINTEGRATION_BODY = 180;
const unsigned char COUNTER_INIT_DESINTEGRATION_BODY = 20;

Actor actorList[MAX_NUMBER_ACTORS];
void cleanActors()
{
  int i;
  for (i = 0; i < MAX_NUMBER_ACTORS; i++)
  {
    actorList[i].Id = 0;
    actorList[i].Life = 255;
  }
}

void cleanActorsButProta()
{
  int i;
  for (i = 0; i < MAX_NUMBER_ACTORS; i++)
  {
    if (i != protaActorIndex)
    {
      actorList[i].Id = 0;
    }
  }
}

/*
  ##   #####  #####    # #    ####  #####  ####  #####
 #  #  #    # #    #  #   #  #    #   #   #    # #    #
#    # #    # #    # #     # #        #   #    # #    #
###### #    # #    # ####### #        #   #    # #####
#    # #    # #    # #     # #    #   #   #    # #   #
#    # #####  #####  #     #  ####    #    ####  #    #
*/
unsigned char addActor(unsigned char actorType, unsigned short X,
                       unsigned char Y, unsigned char Parameter0)
{
  int i;
  void (*initFunction)(int i);

  i = 0;

  // Search for free slot
  while (actorList[i].Id != 0 && i < MAX_NUMBER_ACTORS)
  {
    i++;
  }

  if (i >= MAX_NUMBER_ACTORS)
  {
    printf("No more Actor slots available.\n");
    exit(1);
  }

  // Populate Actor values
  actorList[i].Id = actorType;
  actorList[i].X.Xbytes.X = X;
  actorList[i].X.Xbytes.Xdec = 0;
  actorList[i].Y.Ybytes.Y = Y;
  actorList[i].Y.Ybytes.Ydec = 0;
  actorList[i].Moving = 0; // not moving on creation
  actorList[i].SpeedX.SpeedXWord = 0;
  actorList[i].SpeedY.SpeedYWord = 0;
  actorList[i].Parameter0 = Parameter0;
  actorList[i].CaughtByDoctor = DOCTOR_PATIENT_AVAILABLE_TO_BE_SAVED;
  actorList[i].ControlCfg = actorDefaultByType[actorType].ControlCfg;
  actorList[i].StatusFlags = 0;                                       // invisible by default until engine updates this
  actorList[i].KillLogic = actorDefaultByType[actorType].KillLogic;
  actorList[i].SpriteId = actorDefaultByType[actorType].SpriteId;
  actorList[i].Life = actorDefaultByType[actorType].Life;
  actorList[i].IndexAtActorsSortByStreetX = 0;
  actorList[i].LogicUpdate = actorDefaultByType[actorType].LogicUpdate;
  actorList[i].UpdateScenes = actorDefaultByType[actorType].UpdateScenes;
  actorList[i].LogicInit = actorDefaultByType[actorType].LogicInit;
  actorList[i].IAmHitStatus = actorDefaultByType[actorType].IAmHitStatus; //+1 is exploding

  memcpy(actorList[i].HittableActors, hittableActorsByActor + (9 * (actorType - 1)), 9);

  // Run init function
  initFunction = actorList[i].LogicInit;
  initFunction(i);

  return (char)i;
}

void destroyActor(int actorIndex) { actorList[actorIndex].Id = 0; }

void updateActorLocationBasedOnSpeed(int actorIndex)
{
  unsigned long tmpX;
  unsigned long tmp3bytes;
  signed long tmpSpeed2bytes;

  if (actorList[actorIndex].Moving == 0)
  {
    return;
  }
  // Y
  actorList[actorIndex].Y.Yword =
      actorList[actorIndex].Y.Yword + actorList[actorIndex].SpeedY.SpeedYWord;

  // X
  tmp3bytes = ((unsigned long)((unsigned long)((actorList[actorIndex].X.Xbytes.X << 8) | (unsigned long)actorList[actorIndex].X.Xbytes.Xdec)));
  tmpSpeed2bytes = (signed long)actorList[actorIndex].SpeedX.SpeedXWord;

  tmpX = tmp3bytes + tmpSpeed2bytes;

  actorList[actorIndex].X.Xbytes.Xdec = (unsigned char)(tmpX & 0x000000FF);
  actorList[actorIndex].X.Xbytes.X = (unsigned short)((tmpX >> 8) & 0x0000FFFF);
}

void actorSetSpeedX(int actorIndex, signed short speedX)
{
  actorList[actorIndex].SpeedX.SpeedXWord = speedX;
}

void actorSetSpeedY(int actorIndex, signed short speedY)
{
  actorList[actorIndex].SpeedY.SpeedYWord = speedY;
}

void actorSetSpeed(int actorIndex, signed short speedX,
                   signed short speedY)
{
  actorSetSpeedX(actorIndex, speedX);
  actorSetSpeedX(actorIndex, speedY);
}

// Beware of might be called and Actor.Id could be 0!
void updateSpriteScene(int actorIndex)
{
  void (*updateSpriteFunction)(int i);
  if (actorList[actorIndex].Id != 0)
  {
    updateSpriteFunction = actorList[actorIndex].UpdateScenes;
    updateSpriteFunction(actorIndex);
  }
}

void discardActorNotInboundsAndUpdateIsVisibleFlag(int actorIndex)
{
  if (actorList[actorIndex].X.Xbytes.X < (currentMapPivot - 10) || // check screen bounds
      actorList[actorIndex].X.Xbytes.X > (currentMapPivot + 320 + 10))
  { // No Visible?
    actorList[actorIndex].StatusFlags &= 0xfe; //force 0
    if ((actorList[actorIndex].ControlCfg & 0x01) != 0) //remove from engine if this flag is set
    {
      actorList[actorIndex].Id = 0;
    }
  } else { //Visible
    actorList[actorIndex].StatusFlags |= 0x01; //force 1
  }
}

unsigned char checkIfActorIsAboutToLeaveStreet(int actorIndex)
{
  if (actorList[actorIndex].X.Xbytes.X < ACTOR_LOWER_STREET_MIN || actorList[actorIndex].X.Xbytes.X > streetEndPixels + ACTOR_UPPER_STREET_MAX)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

// intended for machine gun
unsigned char checkIfActorIsAboutToLeaveStreetOffset(int actorIndex, int offset)
{
  if (actorList[actorIndex].X.Xbytes.X < ACTOR_LOWER_STREET_MIN+offset || actorList[actorIndex].X.Xbytes.X + offset > streetEndPixels + ACTOR_UPPER_STREET_MAX)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

void turnActorDirection(int actorIndex)
{
  actorList[actorIndex].Direction = (actorList[actorIndex].Direction == ACTOR_RIGHT) ? ACTOR_LEFT : ACTOR_RIGHT;
  actorList[actorIndex].SpeedX.SpeedXWord = -actorList[actorIndex].SpeedX.SpeedXWord; // reverse speed
}
