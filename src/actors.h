#ifndef ACTORS_H
#define ACTORS_H

void loadSprites();
void cleanActors();
void cleanActorsButProta();
unsigned char addActor(unsigned char actorType, unsigned short X,
                       unsigned char Y, unsigned char Parameter0);
void destroyActor(int actorIndex);

void actorSetSpeedX(int actorIndex, signed short speedX);

void actorSetSpeedY(int actorIndex, signed short speedY);

void actorSetSpeed(int actorIndex, signed short speedX,
                   signed short speedY);

void updateActorLocationBasedOnSpeed(int actorIndex);

void updateSpriteScene(int actorIndex);

#define MAX_NUMBER_ACTORS 20

typedef struct {
  signed char centerOffsetX;  // offset from actorCenter
  signed char centerOffsetY;  // offset from actorCenter
  unsigned char radiusX;
  unsigned char radiusY;
} CollisionBoxInfo;
typedef struct {
  unsigned char width;
  unsigned char height;
  unsigned char *src;
  signed char centerOffsetX;  // this is just for painting purposes, sprite is painted from left top corner
  signed char centerOffsetY;  // this is just for painting purposes, sprite is painted from left top corner
  CollisionBoxInfo *collisionInfo;  // just for collision purposes. It will be used along actor center x,y
} SpriteInfo;



typedef struct {
  unsigned char SpriteId;
  unsigned char Life;
  unsigned char CollisionCfg;
  void (*LogicInit)(int i);
  void (*LogicUpdate)(int i);
  void (*KillLogic)(int i);
  void (*UpdateScenes)(int i);
} ActorInitDefault;

typedef struct {
  unsigned char Id;   // 0 means disabled
  unsigned char Status;
  union {
    unsigned short Yword; // Acceso como un word (16 bits)
    struct {
      unsigned char Ydec; // Byte alto (o bajo, según endianness)
      unsigned char Y;    // Byte bajo (o alto, según endianness)
    } Ybytes;             // Acceso como bytes individuales
  } Y;
  union {
    unsigned char X3bytes[3]; // Acceso como un 3 bytes (24 bits)
    struct {
      unsigned char Xdec; // Byte alto (o bajo, según endianness)
      unsigned short X;   // Word bajo (o alto, según endianness)
    } Xbytes;             // Acceso como bytes individuales
  } X;
/*
Xdec está en X3bytes[0].
X está en X3bytes[1] (byte menos significativo) y X3bytes[2] (byte más significativo).
*/

  unsigned char Moving;

  union {
    signed short SpeedYWord; // Acceso como un word (16 bits)
    struct {
      unsigned char SpeedYdec; // Byte alto (o bajo, según endianness)
      unsigned char SpeedY;    // Byte bajo (o alto, según endianness)
    } Ybytes;             // Acceso como bytes individuales
  } SpeedY;
  union {
    signed short SpeedXWord; // Acceso como un word (16 bits)
    struct {
      unsigned char SpeedXdec; // Byte alto (o bajo, según endianness)
      unsigned char SpeedX;    // Byte bajo (o alto, según endianness)
    } Xbytes;             // Acceso como bytes individuales
  } SpeedX;


  unsigned char SpriteId;
  unsigned char AnimCnt;
  unsigned char Life;         // 0=Kill the actor
  unsigned char CollisionCfg; // 
  unsigned char Direction;    // 1=Up, 2=Down, 3=Left, 4=Right
  unsigned char Parameter0;   // Passed on creation
  unsigned char Counter0;
  unsigned char Counter1;
  unsigned char IndexAtActorsSortByStreetX; // actorsSortByStreetX sorted , so index indicates where this actor is located on the street

  void (*LogicInit)(int i);
  void (*LogicUpdate)(int i);
  void (*KillLogic)(int i); // called when life is 0 (at UpdateAllActors??????)
  void (*UpdateScenes)(int i);
} Actor;



/*
 #####  ######  ######  ### ####### #######     #####   #####  ####### #     # #######  #####  
#     # #     # #     #  #     #    #          #     # #     # #       ##    # #       #     # 
#       #     # #     #  #     #    #          #       #       #       # #   # #       #       
 #####  ######  ######   #     #    #####       #####  #       #####   #  #  # #####    #####  
      # #       #   #    #     #    #                # #       #       #   # # #             # 
#     # #       #    #   #     #    #          #     # #     # #       #    ## #       #     # 
 #####  #       #     # ###    #    #######     #####   #####  ####### #     # #######  #####
*/
#define PROTA_STILL_LEFT 0
#define PROTA_RUN_LEFT_0 1
#define PROTA_RUN_LEFT_1 2
#define PROTA_RUN_LEFT_2 3
#define PROTA_RUN_LEFT_3 4
#define PROTA_RUN_LEFT_4 5
#define PROTA_RUN_LEFT_5 6
#define PROTA_STILL_RIGHT 7
#define PROTA_RUN_RIGHT_0 8
#define PROTA_RUN_RIGHT_1 9
#define PROTA_RUN_RIGHT_2 10
#define PROTA_RUN_RIGHT_3 11
#define PROTA_RUN_RIGHT_4 12
#define PROTA_RUN_RIGHT_5 13

#define PROTA_SHOOTING_LEFT_0 14
#define PROTA_SHOOTING_LEFT_1 15
#define PROTA_SHOOTING_RIGHT_0 16
#define PROTA_SHOOTING_RIGHT_1 17

#define PROTA_HURT_LEFT_0 18
#define PROTA_HURT_LEFT_1 19
#define PROTA_HURT_RIGHT_0 20
#define PROTA_HURT_RIGHT_1 21
#define PROTA_DYING_LEFT_0 22
#define PROTA_DYING_LEFT_1 23
#define PROTA_DYING_RIGHT_0 24
#define PROTA_DYING_RIGHT_1 25



#define ENEMY0_RUN_LEFT_0 14
#define ENEMY0_RUN_LEFT_1 15
#define ENEMY0_RUN_LEFT_2 16
#define ENEMY0_RUN_RIGHT_0 17
#define ENEMY0_RUN_RIGHT_1 18
#define ENEMY0_RUN_RIGHT_2 19






// Directions 1=Up, 2=Down, 3=Left, 4=Right
#define ACTOR_IDLE 0
#define ACTOR_UP 1
#define ACTOR_DOWN 2
#define ACTOR_LEFT 3
#define ACTOR_RIGHT 4

#define ACTOR_PROTA_ID 1
#define ACTOR_ENEMY0_ID 2


#define NUMBER_OF_SPRITE_SCENES   26

extern Actor actorList[MAX_NUMBER_ACTORS];
extern SpriteInfo spriteInfoList[NUMBER_OF_SPRITE_SCENES];
// SpriteId, Life, CollisionCfg, LogicUpdate, KillLogic, UpdateScenes
extern ActorInitDefault actorDefaultByType[3];

#endif
