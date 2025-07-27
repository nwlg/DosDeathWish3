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

void discardActorNotInboundsAndUpdateIsVisibleFlag(int actorIndex);

unsigned char checkIfActorIsAboutToLeaveStreet(int actorIndex);

unsigned char checkIfActorIsAboutToLeaveStreetOffset(int actorIndex, int offset);

void turnActorDirection(int actorIndex);

unsigned char getNextHittableActorIndex(int actorIndex);
unsigned char getNextHittableActorIndexForBazooka(int actorIndex);

unsigned char checkHittableActorsAtActorsSortByStreetX(int indexAtActorsSortByStreetX, int actorIndex);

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
  unsigned char ControlCfg;
  unsigned char IAmHitStatus;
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
  unsigned char ControlCfg;   //if set 
                              //bit 0->Actor destroyed out of screen limits 
  unsigned char StatusFlags;  //MUST BE READONLY. If set
                              //bit 0 -> Actor is visible on screen

  unsigned char Direction;    // 1=Up, 2=Down, 3=Left, 4=Right
  unsigned char Parameter0;   // Passed on creation
  unsigned char Counter0;
  unsigned char Counter1;
  unsigned short Counter2;  //word counter
  unsigned char actorMapX; // to store map coords, just for persistent actors
  unsigned char actorMapY;  // to store map coords, just for persistent actors
  unsigned char CaughtByDoctor; //The actor has been caught by the doctor when he was injured, 0 - no caught, 1 - caught
  unsigned char IndexAtActorsSortByStreetX; // actorsSortByStreetX sorted , so index indicates where this actor is located on the street
  unsigned char HittableActors[9]; //255 means empty
  unsigned char IAmHitStatus;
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

#define ENEMY0_RUN_LEFT_0 26
#define ENEMY0_RUN_LEFT_1 27
#define ENEMY0_RUN_LEFT_2 28
#define ENEMY0_RUN_RIGHT_0 29
#define ENEMY0_RUN_RIGHT_1 30
#define ENEMY0_RUN_RIGHT_2 31

#define ENEMY0_SHOOTING_LEFT_0 32
#define ENEMY0_SHOOTING_LEFT_1 33
#define ENEMY0_SHOOTING_RIGHT_0 34
#define ENEMY0_SHOOTING_RIGHT_1 35

#define ENEMY0_DYING_LEFT_0 36
#define ENEMY0_DYING_LEFT_1 37
#define ENEMY0_DYING_LEFT_2 38
#define ENEMY0_DYING_RIGHT_0 39
#define ENEMY0_DYING_RIGHT_1 40
#define ENEMY0_DYING_RIGHT_2 41

#define ENEMY1_WALKING_LEFT_0 42
#define ENEMY1_WALKING_LEFT_1 43
#define ENEMY1_WALKING_LEFT_2 44
#define ENEMY1_WALKING_LEFT_3 45
#define ENEMY1_WALKING_LEFT_4 46
#define ENEMY1_WALKING_LEFT_5 47
#define ENEMY1_WALKING_RIGHT_0 48
#define ENEMY1_WALKING_RIGHT_1 49
#define ENEMY1_WALKING_RIGHT_2 50
#define ENEMY1_WALKING_RIGHT_3 51
#define ENEMY1_WALKING_RIGHT_4 52
#define ENEMY1_WALKING_RIGHT_5 53

#define ENEMY1_HITTING_LEFT_0 54
#define ENEMY1_HITTING_LEFT_1 55
#define ENEMY1_HITTING_RIGHT_0 56
#define ENEMY1_HITTING_RIGHT_1 57

#define ENEMY1_DYING_LEFT_0 58
#define ENEMY1_DYING_LEFT_1 59
#define ENEMY1_DYING_LEFT_2 60
#define ENEMY1_DYING_RIGHT_0 61
#define ENEMY1_DYING_RIGHT_1 62
#define ENEMY1_DYING_RIGHT_2 63

#define MILADY_WALKING_LEFT_0 64
#define MILADY_WALKING_LEFT_1 65
#define MILADY_WALKING_LEFT_2 66
#define MILADY_WALKING_LEFT_3 67
#define MILADY_WALKING_RIGHT_0 68
#define MILADY_WALKING_RIGHT_1 69
#define MILADY_WALKING_RIGHT_2 70
#define MILADY_WALKING_RIGHT_3 71

#define MILADY_RAISING_SKIRT_LEFT_0 72
#define MILADY_RAISING_SKIRT_LEFT_1 73
#define MILADY_RAISING_SKIRT_RIGHT_0 74
#define MILADY_RAISING_SKIRT_RIGHT_1 75

#define PROTA_STILL_NO_WEAPON_LEFT 76
#define PROTA_RUN_NO_WEAPON_LEFT_0 77
#define PROTA_RUN_NO_WEAPON_LEFT_1 78
#define PROTA_RUN_NO_WEAPON_LEFT_2 79
#define PROTA_RUN_NO_WEAPON_LEFT_3 80
#define PROTA_RUN_NO_WEAPON_LEFT_4 81
#define PROTA_RUN_NO_WEAPON_LEFT_5 82
#define PROTA_STILL_NO_WEAPON_RIGHT 83
#define PROTA_RUN_NO_WEAPON_RIGHT_0 84
#define PROTA_RUN_NO_WEAPON_RIGHT_1 85
#define PROTA_RUN_NO_WEAPON_RIGHT_2 86
#define PROTA_RUN_NO_WEAPON_RIGHT_3 87
#define PROTA_RUN_NO_WEAPON_RIGHT_4 88
#define PROTA_RUN_NO_WEAPON_RIGHT_5 89

#define PROTA_SHOOTING_GUN_LEFT_0 90
#define PROTA_SHOOTING_GUN_LEFT_1 91
#define PROTA_SHOOTING_GUN_LEFT_2 92
#define PROTA_SHOOTING_GUN_RIGHT_0 93
#define PROTA_SHOOTING_GUN_RIGHT_1 94
#define PROTA_SHOOTING_GUN_RIGHT_2 95

#define PROTA_SHOOTING_BAZOOKA_LEFT_0 96
#define PROTA_SHOOTING_BAZOOKA_LEFT_1 97
#define PROTA_SHOOTING_BAZOOKA_LEFT_2 98
#define PROTA_SHOOTING_BAZOOKA_RIGHT_0 99
#define PROTA_SHOOTING_BAZOOKA_RIGHT_1 100
#define PROTA_SHOOTING_BAZOOKA_RIGHT_2 101

#define ACTOR_EXPLOSION_DYING_LEFT_0  102
#define ACTOR_EXPLOSION_DYING_LEFT_1  103
#define ACTOR_EXPLOSION_DYING_LEFT_2  104
#define ACTOR_EXPLOSION_DYING_LEFT_3  105
#define ACTOR_EXPLOSION_DYING_LEFT_4  106
#define ACTOR_EXPLOSION_DYING_RIGHT_0  107
#define ACTOR_EXPLOSION_DYING_RIGHT_1  108
#define ACTOR_EXPLOSION_DYING_RIGHT_2  109
#define ACTOR_EXPLOSION_DYING_RIGHT_3  110
#define ACTOR_EXPLOSION_DYING_RIGHT_4  111

#define PROTA_SHOOTING_MACHINEGUN_LEFT_0 112
#define PROTA_SHOOTING_MACHINEGUN_RIGHT_0 113

#define OLDLADY_WALKING_LEFT_0 114
#define OLDLADY_WALKING_LEFT_1 115
#define OLDLADY_WALKING_LEFT_2 116
#define OLDLADY_WALKING_LEFT_3 117
#define OLDLADY_WALKING_RIGHT_0 118
#define OLDLADY_WALKING_RIGHT_1 119
#define OLDLADY_WALKING_RIGHT_2 120
#define OLDLADY_WALKING_RIGHT_3 121

#define OLDLADY_HITTING_LEFT_0 122
#define OLDLADY_HITTING_LEFT_1 123
#define OLDLADY_HITTING_LEFT_2 124
#define OLDLADY_HITTING_LEFT_3 125
#define OLDLADY_HITTING_LEFT_4 126
#define OLDLADY_HITTING_RIGHT_0 127
#define OLDLADY_HITTING_RIGHT_1 128
#define OLDLADY_HITTING_RIGHT_2 129
#define OLDLADY_HITTING_RIGHT_3 130
#define OLDLADY_HITTING_RIGHT_4 131

#define OLDLADY_DYING_LEFT_0 132  
#define OLDLADY_DYING_LEFT_1 133
#define OLDLADY_DYING_RIGHT_0 134
#define OLDLADY_DYING_RIGHT_1 135

#define ENEMY2_RUN_LEFT_0 136
#define ENEMY2_RUN_LEFT_1 137
#define ENEMY2_RUN_LEFT_2 138
#define ENEMY2_RUN_LEFT_3 139
#define ENEMY2_RUN_LEFT_4 140
#define ENEMY2_RUN_LEFT_5 141
#define ENEMY2_RUN_RIGHT_0 142
#define ENEMY2_RUN_RIGHT_1 143
#define ENEMY2_RUN_RIGHT_2 144
#define ENEMY2_RUN_RIGHT_3 145
#define ENEMY2_RUN_RIGHT_4 146
#define ENEMY2_RUN_RIGHT_5 147

#define ENEMY2_ATTACKING_LEFT_0 148
#define ENEMY2_ATTACKING_LEFT_1 149
#define ENEMY2_ATTACKING_RIGHT_0 150
#define ENEMY2_ATTACKING_RIGHT_1 151

#define ENEMY2_DYING_LEFT_0 152
#define ENEMY2_DYING_LEFT_1 153
#define ENEMY2_DYING_LEFT_2 154
#define ENEMY2_DYING_RIGHT_0 155
#define ENEMY2_DYING_RIGHT_1 156
#define ENEMY2_DYING_RIGHT_2 157

#define DOCTOR_RUNNING_LEFT_0     158
#define DOCTOR_RUNNING_LEFT_1     159
#define DOCTOR_RUNNING_LEFT_2     160
#define DOCTOR_RUNNING_LEFT_3     161
#define DOCTOR_RUNNING_LEFT_4     162
#define DOCTOR_RUNNING_LEFT_5     163
#define DOCTOR_RUNNING_RIGHT_0     164
#define DOCTOR_RUNNING_RIGHT_1     165
#define DOCTOR_RUNNING_RIGHT_2     166
#define DOCTOR_RUNNING_RIGHT_3     167
#define DOCTOR_RUNNING_RIGHT_4     168
#define DOCTOR_RUNNING_RIGHT_5     169

#define DOCTOR_CATCHING_DEAD_LEFT_0     170
#define DOCTOR_CATCHING_DEAD_LEFT_1     171
#define DOCTOR_CATCHING_DEAD_LEFT_2     172
#define DOCTOR_CATCHING_DEAD_LEFT_3     173
#define DOCTOR_CATCHING_DEAD_LEFT_4     174
#define DOCTOR_CATCHING_DEAD_LEFT_5     175
#define DOCTOR_CATCHING_DEAD_RIGHT_0     176
#define DOCTOR_CATCHING_DEAD_RIGHT_1     177
#define DOCTOR_CATCHING_DEAD_RIGHT_2     178
#define DOCTOR_CATCHING_DEAD_RIGHT_3     179
#define DOCTOR_CATCHING_DEAD_RIGHT_4     180
#define DOCTOR_CATCHING_DEAD_RIGHT_5     181

#define POLI_RUNNING_LEFT_0 182
#define POLI_RUNNING_LEFT_1 183
#define POLI_RUNNING_LEFT_2 184
#define POLI_RUNNING_LEFT_3 185
#define POLI_RUNNING_LEFT_4 186
#define POLI_RUNNING_LEFT_5 187
#define POLI_RUNNING_RIGHT_0 188
#define POLI_RUNNING_RIGHT_1 189
#define POLI_RUNNING_RIGHT_2 190
#define POLI_RUNNING_RIGHT_3 191
#define POLI_RUNNING_RIGHT_4 192
#define POLI_RUNNING_RIGHT_5 193

#define POLI_SHOTTING_LEFT_0 194
#define POLI_SHOTTING_LEFT_1 195
#define POLI_SHOTTING_LEFT_2 196
#define POLI_SHOTTING_RIGHT_0 197
#define POLI_SHOTTING_RIGHT_1 198
#define POLI_SHOTTING_RIGHT_2 199

#define POLI_DYING_LEFT_0 200
#define POLI_DYING_LEFT_1 201
#define POLI_DYING_LEFT_2 202
#define POLI_DYING_RIGHT_0 203
#define POLI_DYING_RIGHT_1 204                 
#define POLI_DYING_RIGHT_2 205

#define TELE_NEW_0         206
#define TELE_BROKEN_0      207

#define CHAIR_NEW_0         208
#define CHAIR_BROKEN_0      209

#define TABLE_NEW_0         210
#define TABLE_BROKEN_0      211

#define BOSS_SITTING_0      212
#define BOSS_IS_BEEN_SHOT_0    213

#define ITEM_BAZOOKA_0 214
#define ITEM_GUN_0 215
#define ITEM_MACHINEGUN_0 216
#define ITEM_SHOTGUN_0 217
#define ITEM_ARMOR_0 218
#define ITEM_AIDKIT_0 219
#define ITEM_PLUNGER_0 220


// Directions 0=Left, 1=Right
#define ACTOR_LEFT 0
#define ACTOR_RIGHT 1

#define ACTOR_PROTA_ID      1
#define ACTOR_ENEMY0_ID     2
#define ACTOR_ENEMY1_ID     3
#define ACTOR_MILADY_ID     4
#define ACTOR_EXPLOSION_ID  5
#define ACTOR_OLDLADY_ID    6
#define ACTOR_ENEMY2_ID     7
#define ACTOR_DOCTOR_ID     8
#define ACTOR_POLI_ID       9
#define ACTOR_TELE_ID       10
#define ACTOR_CHAIR_ID       11
#define ACTOR_TABLE_ID       12
#define ACTOR_BOSS0_ID       13
#define ACTOR_ITEM_ID        14

#define NO_STATUS 0
#define GENERIC_BAU_STATUS 0


#define NUMBER_OF_SPRITE_SCENES   222
#define ACTOR_LOWER_STREET_MIN    32+8
#define ACTOR_UPPER_STREET_MAX    64+32+16

extern Actor actorList[MAX_NUMBER_ACTORS];
extern SpriteInfo spriteInfoList[NUMBER_OF_SPRITE_SCENES];
// SpriteId, Life, CollisionCfg, LogicUpdate, KillLogic, UpdateScenes
extern ActorInitDefault actorDefaultByType[15];

#endif
