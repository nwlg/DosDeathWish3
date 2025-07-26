#ifndef ITEML_H
#define ITEML_H


#define ITEMTYPE_BAZOOKA    0  
#define ITEMTYPE_GUN        1
#define ITEMTYPE_MACHINEGUN 2
#define ITEMTYPE_SHOTGUN    3
#define ITEMTYPE_ARMOR      4
#define ITEMTYPE_AIDKIT     5
#define ITEMTYPE_PLUNGER    6


void itemLogicInit(int i);

void itemLogicUpdate(int i);

void itemKillLogic(int i);

void itemUpdateScenesLogic(int i);

#endif
