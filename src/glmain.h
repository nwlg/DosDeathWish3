#ifndef GLMAIN_H
#define GLMAIN_H


extern unsigned char gameStatus;
extern unsigned char gameSubStatus;
extern unsigned char gameOverFlag;
extern unsigned char gamePausedFlag;

extern unsigned char lookAtDirection; // 0 North, 1 East, 2 South , 3 West
extern unsigned char masterMapLocationX;
extern unsigned char masterMapLocationY;
extern unsigned long protaWorldX;
extern unsigned long protaWorldY;

extern unsigned char streetStart;       // on the main map  X or Y depending on lookatDirection
extern unsigned char streetEnd;
extern unsigned short streetEndPixels;


extern unsigned char minimapLayersStatus;  //bit 0->prota
extern unsigned short updateRequests;   //

extern unsigned char controllerStatus;
extern unsigned char previousControllerStatus;
extern unsigned char protaActorIndex;
extern unsigned char *openingScreen;

extern unsigned char currentSelectedWeapon;
extern unsigned char potentiallyCatchable;


extern signed int score;
extern unsigned int highScore;

extern unsigned short ammunition[4]; // 0-bazooka, 1-gun, 2-machinegun, 3-shotgun
extern unsigned char bossesKilledAtTheMoment;

extern unsigned char innocentsKilled;
extern unsigned short peacefulSpawnTicks;
extern unsigned char copsTrustMessagePending;
extern unsigned short copsTrustMessageTicks;

extern unsigned char debugKeyPressed;//TODO: remove

#define ACTOR_Y     57

#define LOOKAT_NORTH    0
#define LOOKAT_EAST     1
#define LOOKAT_SOUTH    2
#define LOOKAT_WEST     3

#define INITIAL_MASTERMAPLOCATION_X     16//2//19//10//13//4//10    // 19 close to final boss
#define INITIAL_MASTERMAPLOCATION_Y     11//16//2//7//14//8//5       // 3 close to final boss
#define INITIAL_LOOKAT                  LOOKAT_NORTH

// Screen location where the door is, before entering final boss area
#define FINALSCREEN_TRIGGER_MASTERMAPLOCATION_X     20
#define FINALSCREEN_TRIGGER_MASTERMAPLOCATION_Y     2

#define FINALSCREEN_MASTERMAPLOCATION_X     20
#define FINALSCREEN_MASTERMAPLOCATION_Y     1


#define GAMESTATUS_INTRO           0
#define GAMESTATUS_MENU            1
#define GAMESTATUS_GAME            2
#define GAMESTATUS_CREDIT_SCENE    3
#define GAMESTATUS_EXIT            4

#define MAX_INNOCENTS_KILLED  15
#define COPS_KILL_PROTA_LOCATION 54
#define SEMIBOSS_PEACEFUL_SPAWN_TICKS 2100
#define COPS_TRUST_MESSAGE_TICKS 700
#define VISIBLE_RANDOM_SPAWN_LIMIT 10

// Compile-time cheats. Set to 1 to prevent Prota injury from enemy hits.
#define CHEAT_PROTA_NO_DAMAGE 0

#define SCAN_UP    0x48
#define SCAN_DOWN  0x50
#define SCAN_LEFT  0x4B
#define SCAN_RIGHT 0x4D
#define SCAN_SPACE 0x39
#define SCAN_N     0x31
#define SCAN_M     0x32
#define SCAN_ENTER 0x1C

// 0-bazooka, 1-gun, 2-machinegun, 3-shotgun
#define WEAPON_BAZOOKA      0
#define WEAPON_GUN          1
#define WEAPON_MACHINEGUN   2
#define WEAPON_SHOTGUN      3


void initStatusAndSubStatus();
void nextStatus();
void nextSubStatus();

void gameLogicMain();

void gameLogicIntro();
void gameLogicMenu();
void gameLogicGame();
void gameLogicCreditScene();
void gameLogicExit();

unsigned char getControllerStatus();

#endif
