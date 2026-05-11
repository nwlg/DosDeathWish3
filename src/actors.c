#include "actors.h"
#include "glmain.h"
#include "video.h"
#include "collision.h"
#include "logic/ene0l.h"
#include "logic/miladyl.h"
#include "logic/ene1l.h"
#include "logic/ene2l.h"
#include "logic/protal.h"
#include "logic/exploding.h"
#include "logic/oldladyl.h"
#include "logic/doctorl.h"
#include "logic/polil.h"
#include "logic/boss0l.h"
#include "logic/telel.h"
#include "logic/chairl.h"
#include "logic/tablel.h"
#include "logic/iteml.h"
#include "logic/finalboss.h"
#include "logic/protabullseye.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

unsigned char Prota_Dying_Scenes[40 * 400];
unsigned char Prota_Running_Shooting_Scenes[31 * 800];
unsigned char Prota_Running_Shooting_Gun_Bazooka_Scenes[30 * 1080];

unsigned char Enemy0_Dying_Scenes[40 * 400];
unsigned char Enemy0_Running_Shooting_Scenes[31 * 400];

unsigned char Enemy1_Dying_Scenes[40 * 400];
unsigned char Enemy1_Walking_Hitting_Scenes[31 * 640];

unsigned char Milady_Walking_RaisingSkirt_Scenes[20 * 456];

unsigned char Actor_Explosion_Dying_Scenes[40 * 560];

unsigned char OldLady_Dying_Scenes[39 * 192];
unsigned char OldLady_Walking_Hitting_Scenes[28 * 630];

unsigned char Enemy2_Dying_Scenes[40 * 400];
unsigned char Enemy2_Running_Attacking_Scenes[28 * 640];

unsigned char Doctor_Running_Catching_Scenes[29 * 960];

unsigned char Poli_Dying_Scenes[40 * 400];

unsigned char Poli_Running_Shooting_Scenes[30 * 720];

unsigned char Tele_New_Broken_Scenes[27 * 62];

unsigned char Chair_New_Broken_Scenes[24 * 46];

unsigned char Table_New_Broken_Scenes[38 * 66];

unsigned char Boss_Sitting_Dying_Scenes[38 * 80];

unsigned char CollectableItems[32 * 128];

unsigned char FinalBoss_Scenes[40 * 160];

const unsigned char COUNTER_DESINTEGRATION_BODY = 180;
const unsigned char COUNTER_INIT_DESINTEGRATION_BODY = 20;



CollisionBoxInfo commonShape = {0, 0, 15, 20};

Actor actorList[MAX_NUMBER_ACTORS];
ActorInitDefault actorDefaultByType[17] = {
    {PROTA_STILL_RIGHT, 10, 0, STATUS_PROTA_HURT_START, &protaLogicInit, &protaLogicUpdate,
     &protaKillLogic, &protaUpdateScenesLogic}, // not in use!
    {PROTA_STILL_RIGHT, 10, 0, STATUS_PROTA_HURT_START,&protaLogicInit, &protaLogicUpdate,
     &protaKillLogic, &protaUpdateScenesLogic}, // ACTOR_PROTA_ID
    {ENEMY0_RUN_RIGHT_0, 10, 0x01, STATUS_ENE0_HURT_START, &enemy0LogicInit, &enemy0LogicUpdate,
     &enemy0KillLogic, &enemy0UpdateScenesLogic}, // ACTOR_ENEMY0_ID
    {ENEMY1_WALKING_RIGHT_0, 10, 0x01, STATUS_ENE1_HURT_START, &enemy1LogicInit, &enemy1LogicUpdate,
     &enemy1KillLogic, &enemy1UpdateScenesLogic}, // ACTOR_ENEMY1_ID
    {MILADY_WALKING_RIGHT_0, 10, 0x01, NO_STATUS ,&miladyLogicInit, &miladyLogicUpdate,
     &miladyKillLogic, &miladyUpdateScenesLogic}, // ACTOR_MILADY_ID
    {OLDLADY_WALKING_RIGHT_0, 10, 0x01, STATUS_OLDLADY_HURT_START ,&oldladyLogicInit, &oldladyLogicUpdate,
     &oldladyKillLogic, &oldladyUpdateScenesLogic}, // ACTOR_OLDLADY_ID
    {ENEMY1_WALKING_RIGHT_0, 10, 0x01, STATUS_ENE2_HURT_START, &enemy2LogicInit, &enemy2LogicUpdate,
     &enemy2KillLogic, &enemy2UpdateScenesLogic}, // ACTOR_ENEMY2_ID
    {POLI_RUNNING_RIGHT_0, 10, 0x01, STATUS_POLI_HURT_0, &poliLogicInit, &poliLogicUpdate,
     &poliKillLogic, &poliUpdateScenesLogic}, // ACTOR_POLI_ID,
    {TELE_NEW_0, 10, 0x00, STATUS_TELE_BROKEN, &teleLogicInit, &teleLogicUpdate,
     &teleKillLogic, &teleUpdateScenesLogic}, // ACTOR_TELE_ID
    {CHAIR_NEW_0, 10, 0x00, STATUS_CHAIR_BROKEN, &chairLogicInit, &chairLogicUpdate,
     &chairKillLogic, &chairUpdateScenesLogic}, // ACTOR_CHAIR_ID
    {TABLE_NEW_0, 10, 0x00, STATUS_TABLE_BROKEN, &tableLogicInit, &tableLogicUpdate,
     &tableKillLogic, &tableUpdateScenesLogic}, // ACTOR_TABLE_ID
    {BOSS_SITTING_0, 10, 0x00, STATUS_BOSS_HAS_BEEN_SHOT, &bossLogicInit, &bossLogicUpdate,
     &bossKillLogic, &bossUpdateScenesLogic}, // ACTOR_BOSS0_ID
    {ITEM_BAZOOKA_0, 10, 0x00, 0, &itemLogicInit, &itemLogicUpdate,
     &itemKillLogic, &itemUpdateScenesLogic}, // ACTOR_ITEM_ID
    {ACTOR_EXPLOSION_DYING_RIGHT_0, 10, 0x01, NO_STATUS ,&explodingLogicInit, &explodingLogicUpdate,
     &explodingKillLogic, &explodingUpdateScenesLogic}, // ACTOR_EXPLOSION_ID
    {DOCTOR_RUNNING_RIGHT_0, 10, 0x01, NO_STATUS, &doctorLogicInit, &doctorLogicUpdate,
     &doctorKillLogic, &doctorUpdateScenesLogic}, // ACTOR_DOCTOR_ID
    {FINALBOSS_WALK_0, 8, 0x00, STATUS_FINALBOSS_STILL, &finalbossLogicInit, &finalbossLogicUpdate, 
     &finalbossKillLogic, &finalbossUpdateScenesLogic}, // ACTOR_FINALBOSS_ID
     {PROTA_BULLSEYE_0, 10, 0x00, GENERIC_BAU_STATUS, &protabullseyeLogicInit, &protabullseyeLogicUpdate, //beware of health
     &protabullseyeKillLogic, &protabullseyeUpdateScenesLogic} // ACTOR_PROTA_BULLSEYE_ID     
};

// HittableActors
//  Prota is first entry and so on
unsigned char hittableActorsByActor[16 * 9] = {
    ACTOR_ENEMY0_ID, ACTOR_ENEMY1_ID, ACTOR_ENEMY2_ID, ACTOR_OLDLADY_ID, ACTOR_POLI_ID,ACTOR_TELE_ID,ACTOR_CHAIR_ID,ACTOR_TABLE_ID,ACTOR_BOSS0_ID,     // ACTOR_PROTA_ID
    ACTOR_PROTA_ID, ACTOR_POLI_ID, ACTOR_OLDLADY_ID, 255, 255, 255, 255, 255,255,                                      // ACTOR_ENEMY0_ID
    ACTOR_PROTA_ID, ACTOR_ENEMY0_ID, ACTOR_OLDLADY_ID, ACTOR_POLI_ID, 255, 255, 255, 255,255,                              // ACTOR_ENEMY1_ID
    255, 255, 255,255,255,255,255,255,255,                                                                              // ACTOR_MILADY_ID
    ACTOR_ENEMY1_ID,255,255,255,255,255,255,255,255,                                                                   // ACTOR_OLDLADY_ID
    ACTOR_PROTA_ID, ACTOR_ENEMY0_ID, ACTOR_OLDLADY_ID, ACTOR_POLI_ID,255,255,255,255,255,                                // ACTOR_ENEMY2_ID
    ACTOR_ENEMY0_ID, ACTOR_ENEMY1_ID, ACTOR_ENEMY2_ID,255,255,255,255,255,255,                                            // ACTOR_POLI_ID
    255, 255, 255, 255, 255,255,255,255,255,                                                                              // ACTOR_TELE_ID
    255, 255, 255, 255, 255,255,255,255,255,                                                                              // ACTOR_CHAIR_ID
    255, 255, 255, 255, 255,255,255,255,255,                                                                             // ACTOR_TABLE_ID
    255, 255, 255, 255, 255,255,255,255,255,                                                                           // ACTOR_BOSS0_ID                        
    255, 255, 255, 255, 255,255,255,255,255,                                                                          // ACTOR_ITEM_ID  
    255,255,255,255,255,255,255,255,255,                                                                              // ACTOR_EXPLOSION_ID
    255,255,255,255, 255,255,255,255,255,                                                                              // ACTOR_DOCTOR_ID
    255,255,255,255, 255,255,255,255,255,                                                                              // ACTOR_FINALBOSS_ID
    255,255,255,255, 255,255,255,255,255                                                                              // ACTOR_PROTA_BULLSEYE_ID    
  }; 

SpriteInfo spriteInfoList[NUMBER_OF_SPRITE_SCENES] = {
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 0), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 1), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 2), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 3), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 4), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 5), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 6), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 7), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 8), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 9), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 10), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 11), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 12), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 13), -15, -20, &commonShape},

    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 14), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 15), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 16), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 17), -15, -20, &commonShape},

    {40, 40, Prota_Dying_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 3), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 4), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 5), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 6), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 7), -20, -20, &commonShape},

    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 0), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 1), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 2), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 3), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 4), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 5), -15, -20, &commonShape},

    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 6), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 7), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 8), -15, -20, &commonShape},
    {31, 40, Enemy0_Running_Shooting_Scenes + (31 * 40 * 9), -15, -20, &commonShape},

    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 3), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 4), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 5), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 6), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 7), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 8), -20, -20, &commonShape},
    {40, 40, Enemy0_Dying_Scenes + (40 * 40 * 9), -20, -20, &commonShape},

    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 0), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 1), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 2), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 3), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 4), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 5), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 6), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 7), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 8), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 9), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 10), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 11), -15, -20, &commonShape},

    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 12), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 13), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 14), -15, -20, &commonShape},
    {31, 40, Enemy1_Walking_Hitting_Scenes + (31 * 40 * 15), -15, -20, &commonShape},

    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 3), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 4), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 5), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 6), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 7), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 8), -20, -20, &commonShape},
    {40, 40, Enemy1_Dying_Scenes + (40 * 40 * 9), -20, -20, &commonShape},

    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 0), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 1), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 2), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 3), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 4), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 5), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 6), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 7), -20, -20, &commonShape},
    
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 8), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 9), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 10), -20, -20, &commonShape},
    {20, 38, Milady_Walking_RaisingSkirt_Scenes + (20 * 38 * 11), -20, -20, &commonShape},

    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 0), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 1), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 2), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 3), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 4), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 5), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 6), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 7), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 8), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 9), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 10), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 11), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 12), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 13), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 14), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 15), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 16), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 17), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 18), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 19), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 20), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 21), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 22), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 23), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 24), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Gun_Bazooka_Scenes + (30 * 40 * 25), -15, -20, &commonShape},

    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 3), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 4), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 5), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 6), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 7), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 8), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 9), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 10), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 11), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 12), -20, -20, &commonShape},
    {40, 40, Actor_Explosion_Dying_Scenes + (40 * 40 * 13), -20, -20, &commonShape},

    //machine gun
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 18), -15, -20, &commonShape},
    {30, 40, Prota_Running_Shooting_Scenes + (30 * 40 * 19), -15, -20, &commonShape},

    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 0), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 1), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 2), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 3), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 4), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 5), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 6), -15, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 7), -15, -15, &commonShape},

    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 8), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 9), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 10), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 11), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 12), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 13), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 14), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 15), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 16), -5, -15, &commonShape},
    {28, 35, OldLady_Walking_Hitting_Scenes + (28 * 35 * 17), -5, -15, &commonShape},

    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 0), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 1), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 2), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 3), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 4), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 5), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 6), -15, -5, &commonShape},
    {39, 24, OldLady_Dying_Scenes + (39 * 24 * 7), -15, -5, &commonShape},

    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 0), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 1), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 2), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 3), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 4), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 5), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 6), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 7), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 8), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 9), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 10), -15, -20, &commonShape},

    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 11), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 12), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 13), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 14), -15, -20, &commonShape},
    {28, 40, Enemy2_Running_Attacking_Scenes + (28 * 40 * 15), -15, -20, &commonShape},

    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 3), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 4), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 5), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 6), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 7), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 8), -20, -20, &commonShape},
    {40, 40, Enemy2_Dying_Scenes + (40 * 40 * 9), -20, -20, &commonShape},
    
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 0), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 1), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 2), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 3), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 4), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 5), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 6), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 7), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 8), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 9), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 10), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 11), -15, -20, &commonShape},

    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 12), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 13), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 14), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 15), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 16), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 17), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 18), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 19), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 20), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 21), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 22), -15, -20, &commonShape},
    {29, 40, Doctor_Running_Catching_Scenes + (29 * 40 * 23), -15, -20, &commonShape},

    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 0), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 1), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 2), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 3), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 4), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 5), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 6), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 7), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 8), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 9), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 10), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 11), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 12), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 13), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 14), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 15), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 16), -15, -20, &commonShape},
    {30, 40, Poli_Running_Shooting_Scenes + (30 * 40 * 17), -15, -20, &commonShape},

    {40, 40, Poli_Dying_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 3), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 4), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 5), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 6), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 7), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 8), -20, -20, &commonShape},
    {40, 40, Poli_Dying_Scenes + (40 * 40 * 9), -20, -20, &commonShape},


    {27, 31, Tele_New_Broken_Scenes + (27 * 31 * 0), -20, -5, &commonShape},
    {27, 31, Tele_New_Broken_Scenes + (27 * 31 * 1), -20, -5, &commonShape},

    {24, 23, Chair_New_Broken_Scenes + (24 * 23 * 0), -20, 0, &commonShape},
    {24, 23, Chair_New_Broken_Scenes + (24 * 23 * 1), -20, 0, &commonShape},

    {38, 33, Table_New_Broken_Scenes + (38 * 33 * 0), -20, -10, &commonShape},
    {38, 33, Table_New_Broken_Scenes + (38 * 33 * 1), -20, -10, &commonShape},
  
    {38, 40, Boss_Sitting_Dying_Scenes + (38 * 40 * 0), -20, -20, &commonShape},
    {38, 40, Boss_Sitting_Dying_Scenes + (38 * 40 * 1), -20, -20, &commonShape},

    {40, 40, Prota_Dying_Scenes + (40 * 40 * 8), -20, -20, &commonShape},
    {40, 40, Prota_Dying_Scenes + (40 * 40 * 9), -20, -20, &commonShape},

    {32, 16, CollectableItems + (32 * 16 * 0), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 1), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 2), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 3), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 4), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 5), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 6), -16, -8, &commonShape},
    {32, 16, CollectableItems + (32 * 16 * 7), -16, -8, &commonShape},

    {40, 40, FinalBoss_Scenes + (40 * 40 * 0), -20, -20, &commonShape},
    {40, 40, FinalBoss_Scenes + (40 * 40 * 1), -20, -20, &commonShape},
    {40, 40, FinalBoss_Scenes + (40 * 40 * 2), -20, -20, &commonShape},
    {40, 40, FinalBoss_Scenes + (40 * 40 * 3), -20, -20, &commonShape}
  };

void loadFile(char *filename, unsigned char *dest)
{
  FILE *file;
  size_t fileSize;

  file = fopen(filename, "rb");
  if (file == NULL)
  {
    printf("Error opening file %s\n", filename);
    exit(1);
  }

  // Obtener el tamaño del archivo
  fseek(file, 0, SEEK_END); // Mover el cursor al final
  fileSize = ftell(file);   // Obtener la posición (tamaño)
  fseek(file, 0, SEEK_SET); // Volver al inicio

  // Leer el archivo en el buffer
  fread(dest, 1, fileSize, file);
  fclose(file);
}

void loadSprites()
{
  loadFile("bin\\pro_0.raw", Prota_Dying_Scenes);
  loadFile("bin\\pro_1.raw", Prota_Running_Shooting_Scenes);
  loadFile("bin\\pro_2.raw", Prota_Running_Shooting_Gun_Bazooka_Scenes);

  loadFile("bin\\ene0_0.raw", Enemy0_Dying_Scenes);
  loadFile("bin\\ene0_1.raw", Enemy0_Running_Shooting_Scenes);

  loadFile("bin\\ene1_0.raw", Enemy1_Dying_Scenes);
  loadFile("bin\\ene1_1.raw", Enemy1_Walking_Hitting_Scenes);

  loadFile("bin\\milady_0.raw", Milady_Walking_RaisingSkirt_Scenes);
  loadFile("bin\\explosio.raw", Actor_Explosion_Dying_Scenes);

  loadFile("bin\\oldLdy_0.raw", OldLady_Dying_Scenes);
  loadFile("bin\\oldLdy_1.raw", OldLady_Walking_Hitting_Scenes);

  loadFile("bin\\ene2_0.raw", Enemy2_Dying_Scenes);
  loadFile("bin\\ene2_1.raw", Enemy2_Running_Attacking_Scenes);

  loadFile("bin\\doctor_0.raw", Doctor_Running_Catching_Scenes);

  loadFile("bin\\poli_0.raw", Poli_Dying_Scenes);
  loadFile("bin\\poli_1.raw", Poli_Running_Shooting_Scenes);

  loadFile("bin\\tele_0.raw", Tele_New_Broken_Scenes);

  loadFile("bin\\chair_0.raw", Chair_New_Broken_Scenes);

  loadFile("bin\\table_0.raw", Table_New_Broken_Scenes);

  loadFile("bin\\boss_0.raw", Boss_Sitting_Dying_Scenes);
  
  loadFile("bin\\items.raw", CollectableItems);

  loadFile("bin\\fboss.raw", FinalBoss_Scenes);
}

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
