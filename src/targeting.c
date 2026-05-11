#include "targeting.h"
#include "actors.h"
#include "collision.h"
#include "glmain.h"

// Helper function to find the next hittable actor index
static unsigned char findNextHittableActorIndex(int startIndex, int endIndex, int step, int actorIndex)
{
  int i = startIndex;
  unsigned char retVal;

  while (i != endIndex)
  {
    if (actorsSortByStreetX[i] == 255)
    {
      return 255;
    }
    if ((retVal = checkHittableActorsAtActorsSortByStreetX(i, actorIndex)) != 255)
    {
      return retVal; // actor index at actorList
    }
    i += step;
  }
  return 255;
}

// finds from prota perspective
static unsigned char findNextHittableActorIndexBazooka(int startIndex, int endIndex, int step)
{
  int i = startIndex;
  unsigned char retVal;

  while (i != endIndex)
  {
    if (actorsSortByStreetX[i] == 255)
    {
      return 255;
    }
    if ((retVal = checkHittableActorsAtActorsSortByStreetX(i, protaActorIndex)) != 255)
    {
      return retVal; // actor index at actorList
    }
    i += step;
  }
  return 255;
}

// Return actorList index or 255 (nothing hittable)
unsigned char getNextHittableActorIndex(int actorIndex)
{
  int startIndex, endIndex, step;

  if (actorList[actorIndex].Direction == ACTOR_RIGHT)
  {
    if (actorList[actorIndex].IndexAtActorsSortByStreetX == MAX_NUMBER_ACTORS - 1)
    {
      return 255;
    }
    startIndex = actorList[actorIndex].IndexAtActorsSortByStreetX + 1;
    endIndex = MAX_NUMBER_ACTORS;
    step = 1;
  }
  else
  { // ACTOR_LEFT
    if (actorList[actorIndex].IndexAtActorsSortByStreetX == 0)
    {
      return 255;
    }
    startIndex = actorList[actorIndex].IndexAtActorsSortByStreetX - 1;
    endIndex = -1;
    step = -1;
  }

  return findNextHittableActorIndex(startIndex, endIndex, step, actorIndex);
}

// Return actorList index or 255 (nothing hittable)
unsigned char getNextHittableActorIndexForBazooka(int actorIndex)
{
  int startIndex, endIndex, step;

  if (actorList[protaActorIndex].Direction == ACTOR_RIGHT) // check from prota direction perspective
  {
    if (actorList[actorIndex].IndexAtActorsSortByStreetX == MAX_NUMBER_ACTORS - 1)
    {
      return 255;
    }
    startIndex = actorList[actorIndex].IndexAtActorsSortByStreetX + 1;
    endIndex = MAX_NUMBER_ACTORS;
    step = 1;
  }
  else
  { // ACTOR_LEFT
    if (actorList[actorIndex].IndexAtActorsSortByStreetX == 0)
    {
      return 255;
    }
    startIndex = actorList[actorIndex].IndexAtActorsSortByStreetX - 1;
    endIndex = -1;
    step = -1;
  }

  return findNextHittableActorIndexBazooka(startIndex, endIndex, step);
}

// Return actorIndex at actorList-found, 255 - not found
unsigned char checkHittableActorsAtActorsSortByStreetX(int indexAtActorsSortByStreetX, int actorIndex)
{
  unsigned char *hittableActors = actorList[actorIndex].HittableActors;
  unsigned char targetActorIndex = actorsSortByStreetX[indexAtActorsSortByStreetX];
  unsigned char targetActorId = actorList[targetActorIndex].Id;
  int i;

  if ((actorList[targetActorIndex].StatusFlags & 0x01) == 0)
  {
    return 255;
  }

  if (gameOverFlag!=0 && ((targetActorId == ACTOR_PROTA_ID) || (actorList[actorIndex].Id == ACTOR_PROTA_ID)))
  {
    return 255; // if game over, prota is not taken into account (cadaver on the street)
  }

  for (i = 0; i < 9; i++)
  {
    if (hittableActors[i] == 255)
    {
      return 255; // No more hittable actors
    }
    if (hittableActors[i] == targetActorId)
    {
      return actorsSortByStreetX[indexAtActorsSortByStreetX]; // Found a match
    }
  }
  return 255; // No match found
}
