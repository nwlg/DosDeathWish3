#ifndef GSLGAME_H
#define GSLGAME_H

#define GAMESUBSTATUS_GAME_INIT         0
#define GAMESUBSTATUS_GAME_STARTSTAGE   1
#define GAMESUBSTATUS_GAME_STARTSCREEN  2
#define GAMESUBSTATUS_GAME_MAINLOOP     3
#define GAMESUBSTATUS_GAME_ENDSCREEN    4
#define GAMESUBSTATUS_GAME_ENDSTAGE     5
#define GAMESUBSTATUS_GAME_EXIT         6

#define GAMESUBSTATUS_CREDIT_SCENE_INIT         0
#define GAMESUBSTATUS_CREDIT_SCENE_STARTSTAGE   1

void gameSubstatus_Game_Init();
void gameSubstatus_Game_StartStage();
void gameSubstatus_Game_StartScreen();
void gameSubstatus_Game_MainLoop();
void gameSubstatus_Game_EndScreen();
void gameSubstatus_Game_EndStage();
void gameSubstatus_Game_Exit();

void gameSubstatus_CreditScene_Init();
void gameSubstatus_CreditScene_StartStage();


void updateAllActors();
void potentiallyCatchableActorLogic(int i);
void paintSpritesOnScreenMemoryBuffer();
void updateScrollLogic();
void updateMasterMapLocationXYAndProtaWorldXY(int actorIndex);
void processUpdateRequest();
void updateProtaWorldLocation();
void updateMasterMapLocation();
void getReadyProtaAtStreetLocationAndSetScreenScroll();

void spawnActors(unsigned char alwaysSpawn);


void getReadyPrinterForNextOutput();
void initPrinterArea();
void writeOnPrinterArea(unsigned char *str);
void updatePrinterAreaIfStillWritting();

void updateScoreOnDashboard();
void addScore(int value, int actorIndex);
void updateAmmoOnDashboard();
void updateAmmunition(int value, unsigned char weapon);
void updateCompassOnScreen();
void updateBossesFaces();
#endif
