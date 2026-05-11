#include "iteml.h"
#include "../actors.h"
#include "../glmain.h"
#include "../hud.h"
#include "../main.h"
#include "../map.h"
#include "../printer.h"
#include "../video.h"

// Parameter0 has the itemType

void itemLogicInit(int i) {
  unsigned char itemType;

  itemType = actorList[i].Parameter0;
  actorList[i].Moving = 0;
  actorList[i].SpriteId = ITEM_BAZOOKA_0 + actorList[i].Parameter0;
  if (itemType == ITEMTYPE_PURSE || itemType == ITEMTYPE_AIDKIT || itemType == ITEMTYPE_PLUNGER ) {
    actorList[i].Y.Ybytes.Y = ACTOR_Y +8+4;
  } 
  if (itemType == ITEMTYPE_ARMOR) {
    actorList[i].Y.Ybytes.Y = ACTOR_Y +8+8;
  } 
}

void itemLogicUpdate(int i) {
  unsigned char itemType;

  // check if actor takes you
  if (actorList[protaActorIndex].X.Xbytes.X < actorList[i].X.Xbytes.X + 16 &&
      actorList[protaActorIndex].X.Xbytes.X > actorList[i].X.Xbytes.X - 16) {
    // Collision (sort of ...)
    actorList[i].Id = 0;
    itemType = actorList[i].Parameter0;

    if (itemType <= ITEMTYPE_PLUNGER) {
      cleanItemOrBossFromFullMiniMapBitmapItemsAndPersistentActors(i); // clean
                                                                      // from
                                                                      // fullMiniMapBitmapItemsAndPersistentActors
    }
    // Apply item effect (more bullets, etc)
    switch (itemType) {
    case ITEMTYPE_BAZOOKA:
      updateAmmunition(10, actorList[i].Parameter0);
      writeOnPrinterArea("BAZOOKA AMMO    FOUND");
      break;
    case ITEMTYPE_GUN:
      updateAmmunition(40, actorList[i].Parameter0);
      writeOnPrinterArea("YOU HAVE FOUND  40 BULLETS FOR  YOUR GUN");
      break;
    case ITEMTYPE_MACHINEGUN:
      updateAmmunition(50, actorList[i].Parameter0);
      writeOnPrinterArea("YOUR MACHINE GUN IS FED WITH 50 EXTRA BULLETS");
      break;
    case ITEMTYPE_SHOTGUN:
      updateAmmunition(20, actorList[i].Parameter0);
      writeOnPrinterArea("SHOTGUN AMMO    STASH INCREASED");
      break;
    case ITEMTYPE_AIDKIT:
      actorList[protaActorIndex].Life = 1; // heal
      updateRequests |= 0x0040;            // update injury bar
      writeOnPrinterArea("HEALTH RESTORED DUE TO AID KIT");
      break;
    case ITEMTYPE_PURSE:
      addScore(50, 0); //actor index is not used in this case
      writeOnPrinterArea("PURSE FOUND AND SCORE INCREASED");
      break;
    case ITEMTYPE_ARMOR:
      // TODO: load from memory, and redraw on request , not from here
      bulletproofVest = loadBinaryFile("bin\\bulletPV.raw", 40 * 40);
      overwriteBufferWithAnotherBufferExt(
          frameBufferOnRam + (384 * 149) + 32 + 269, bulletproofVest, 40, 40,
          GAME_SCREEN_WIDTH + 64);
      writeOnPrinterArea("YOU HAVE GOT A  NEW BULLETPROOF VEST");
      break;
    case ITEMTYPE_PLUNGER:
      addScore(40, 0); //actor index is not used in this case
      writeOnPrinterArea(
          "PLUNGER FOUND   BUT NOT SURE    WHAT TO DO WITH THAT");
      break;
    }

    // remove from mapItems
    mapItems[getMasterMapXYOffset(actorList[i].actorMapX,
                                  actorList[i].actorMapY)] = 0;
  }
}

void itemKillLogic(int i) {}

void itemUpdateScenesLogic(int i) {}
