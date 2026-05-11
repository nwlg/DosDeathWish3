#include "actors.h"
#include "logic/boss0l.h"
#include "logic/chairl.h"
#include "logic/doctorl.h"
#include "logic/ene0l.h"
#include "logic/ene1l.h"
#include "logic/ene2l.h"
#include "logic/exploding.h"
#include "logic/finalboss.h"
#include "logic/iteml.h"
#include "logic/miladyl.h"
#include "logic/oldladyl.h"
#include "logic/polil.h"
#include "logic/protabullseye.h"
#include "logic/protal.h"
#include "logic/tablel.h"
#include "logic/telel.h"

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
