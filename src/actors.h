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

void actorSetSpeed(int actorIndex, signed short speedX, signed short speedY);

void updateActorLocationBasedOnSpeed(int actorIndex);

void updateSpriteScene(int actorIndex);

void discardActorNotInboundsAndUpdateIsVisibleFlag(int actorIndex);

unsigned char checkIfActorIsAboutToLeaveStreet(int actorIndex);

unsigned char checkIfActorIsAboutToLeaveStreetOffset(int actorIndex,
                                                     int offset);

void turnActorDirection(int actorIndex);

unsigned char getNextHittableActorIndex(int actorIndex);
unsigned char getNextHittableActorIndexForBazooka(int actorIndex);

unsigned char
checkHittableActorsAtActorsSortByStreetX(int indexAtActorsSortByStreetX,
                                         int actorIndex);

#define MAX_NUMBER_ACTORS 20

extern const unsigned char COUNTER_DESINTEGRATION_BODY;
extern const unsigned char COUNTER_INIT_DESINTEGRATION_BODY;

typedef struct {
  signed char centerOffsetX; // offset from actorCenter
  signed char centerOffsetY; // offset from actorCenter
  unsigned char radiusX;
  unsigned char radiusY;
} CollisionBoxInfo;
typedef struct {
  unsigned char width;
  unsigned char height;
  unsigned char *src;
  signed char centerOffsetX; // this is just for painting purposes, sprite is
                             // painted from left top corner
  signed char centerOffsetY; // this is just for painting purposes, sprite is
                             // painted from left top corner
  CollisionBoxInfo *collisionInfo; // just for collision purposes. It will be
                                   // used along actor center x,y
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
  unsigned char Id; // 0 means disabled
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
  X está en X3bytes[1] (byte menos significativo) y X3bytes[2] (byte más
  significativo).
  */

  unsigned char Moving;

  union {
    signed short SpeedYWord; // Acceso como un word (16 bits)
    struct {
      unsigned char SpeedYdec; // Byte alto (o bajo, según endianness)
      unsigned char SpeedY;    // Byte bajo (o alto, según endianness)
    } Ybytes;                  // Acceso como bytes individuales
  } SpeedY;
  union {
    signed short SpeedXWord; // Acceso como un word (16 bits)
    struct {
      unsigned char SpeedXdec; // Byte alto (o bajo, según endianness)
      unsigned char SpeedX;    // Byte bajo (o alto, según endianness)
    } Xbytes;                  // Acceso como bytes individuales
  } SpeedX;

  unsigned short SpriteId;
  unsigned char AnimCnt;
  unsigned char Life;       // 0=Kill the actor
  unsigned char ControlCfg; // if set
                            // bit 0->Actor destroyed out of screen limits
  unsigned char StatusFlags; // MUST BE READONLY. If set
                             // bit 0 -> Actor is visible on screen

  unsigned char Direction;  // 1=Up, 2=Down, 3=Left, 4=Right
  unsigned char Parameter0; // Passed on creation
  unsigned char Counter0;
  unsigned char Counter1;
  unsigned short Counter2; // word counter
  unsigned short Counter3; // word counter
  unsigned char actorMapX; // to store map coords, just for persistent actors
  unsigned char actorMapY; // to store map coords, just for persistent actors
  unsigned char CaughtByDoctor; // The actor has been caught by the doctor when
                                // he was injured, 0 - no caught, 1 - caught , 255 - deintegrated
  unsigned char IndexAtActorsSortByStreetX; // actorsSortByStreetX sorted , so
                                            // index indicates where this actor
                                            // is located on the street
  unsigned char HittableActors[9];          // 255 means empty
  unsigned char IAmHitStatus;
  void (*LogicInit)(int i);
  void (*LogicUpdate)(int i);
  void (*KillLogic)(int i); // called when life is 0 (at UpdateAllActors??????)
  void (*UpdateScenes)(int i);
} Actor;

/*
 #####  ######  ######  ### ####### #######     #####   #####  ####### #     #
#######  ##### #     # #     # #     #  #     #    #          #     # #     # #
##    # #       #     # #       #     # #     #  #     #    #          #       #
#       # #   # #       #
 #####  ######  ######   #     #    #####       #####  #       #####   #  #  #
#####    ##### # #       #   #    #     #    #                # #       # #   #
# #             # #     # #       #    #   #     #    #          #     # #     #
#       #    ## #       #     #
 #####  #       #     # ###    #    #######     #####   #####  ####### #     #
#######  #####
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
#define ENEMY0_DYING_LEFT_3 39
#define ENEMY0_DYING_LEFT_4 40
#define ENEMY0_DYING_RIGHT_0 41
#define ENEMY0_DYING_RIGHT_1 42
#define ENEMY0_DYING_RIGHT_2 43
#define ENEMY0_DYING_RIGHT_3 44
#define ENEMY0_DYING_RIGHT_4 45

#define ENEMY1_WALKING_LEFT_0 46
#define ENEMY1_WALKING_LEFT_1 47
#define ENEMY1_WALKING_LEFT_2 48
#define ENEMY1_WALKING_LEFT_3 49
#define ENEMY1_WALKING_LEFT_4 50
#define ENEMY1_WALKING_LEFT_5 51
#define ENEMY1_WALKING_RIGHT_0 52
#define ENEMY1_WALKING_RIGHT_1 53
#define ENEMY1_WALKING_RIGHT_2 54
#define ENEMY1_WALKING_RIGHT_3 55
#define ENEMY1_WALKING_RIGHT_4 56
#define ENEMY1_WALKING_RIGHT_5 57

#define ENEMY1_HITTING_LEFT_0 58
#define ENEMY1_HITTING_LEFT_1 59
#define ENEMY1_HITTING_RIGHT_0 60
#define ENEMY1_HITTING_RIGHT_1 61

#define ENEMY1_DYING_LEFT_0 62
#define ENEMY1_DYING_LEFT_1 63
#define ENEMY1_DYING_LEFT_2 64
#define ENEMY1_DYING_LEFT_3 65
#define ENEMY1_DYING_LEFT_4 66
#define ENEMY1_DYING_RIGHT_0 67
#define ENEMY1_DYING_RIGHT_1 68
#define ENEMY1_DYING_RIGHT_2 69
#define ENEMY1_DYING_RIGHT_3 70
#define ENEMY1_DYING_RIGHT_4 71

#define MILADY_WALKING_LEFT_0 72
#define MILADY_WALKING_LEFT_1 73
#define MILADY_WALKING_LEFT_2 74
#define MILADY_WALKING_LEFT_3 75
#define MILADY_WALKING_RIGHT_0 76
#define MILADY_WALKING_RIGHT_1 77
#define MILADY_WALKING_RIGHT_2 78
#define MILADY_WALKING_RIGHT_3 79

#define MILADY_RAISING_SKIRT_LEFT_0 80
#define MILADY_RAISING_SKIRT_LEFT_1 81
#define MILADY_RAISING_SKIRT_RIGHT_0 82
#define MILADY_RAISING_SKIRT_RIGHT_1 83

#define PROTA_STILL_NO_WEAPON_LEFT        84
#define PROTA_RUN_NO_WEAPON_LEFT_0        85
#define PROTA_RUN_NO_WEAPON_LEFT_1        86
#define PROTA_RUN_NO_WEAPON_LEFT_2        87
#define PROTA_RUN_NO_WEAPON_LEFT_3        88
#define PROTA_RUN_NO_WEAPON_LEFT_4        89
#define PROTA_RUN_NO_WEAPON_LEFT_5        90

#define PROTA_STILL_NO_WEAPON_RIGHT       91
#define PROTA_RUN_NO_WEAPON_RIGHT_0       92
#define PROTA_RUN_NO_WEAPON_RIGHT_1       93
#define PROTA_RUN_NO_WEAPON_RIGHT_2       94
#define PROTA_RUN_NO_WEAPON_RIGHT_3       95
#define PROTA_RUN_NO_WEAPON_RIGHT_4       96
#define PROTA_RUN_NO_WEAPON_RIGHT_5       97

#define PROTA_SHOOTING_GUN_LEFT_0         98
#define PROTA_SHOOTING_GUN_LEFT_1         99
#define PROTA_SHOOTING_GUN_LEFT_2        100
#define PROTA_SHOOTING_GUN_RIGHT_0       101
#define PROTA_SHOOTING_GUN_RIGHT_1       102
#define PROTA_SHOOTING_GUN_RIGHT_2       103

#define PROTA_SHOOTING_BAZOOKA_LEFT_0    104
#define PROTA_SHOOTING_BAZOOKA_LEFT_1    105
#define PROTA_SHOOTING_BAZOOKA_LEFT_2    106
#define PROTA_SHOOTING_BAZOOKA_RIGHT_0   107
#define PROTA_SHOOTING_BAZOOKA_RIGHT_1   108
#define PROTA_SHOOTING_BAZOOKA_RIGHT_2   109

#define ACTOR_EXPLOSION_DYING_LEFT_0     110
#define ACTOR_EXPLOSION_DYING_LEFT_1     111
#define ACTOR_EXPLOSION_DYING_LEFT_2     112
#define ACTOR_EXPLOSION_DYING_LEFT_3     113
#define ACTOR_EXPLOSION_DYING_LEFT_4     114
#define ACTOR_EXPLOSION_DYING_LEFT_5     115
#define ACTOR_EXPLOSION_DYING_LEFT_6     116

#define ACTOR_EXPLOSION_DYING_RIGHT_0    117
#define ACTOR_EXPLOSION_DYING_RIGHT_1    118
#define ACTOR_EXPLOSION_DYING.RIGHT_2    119
#define ACTOR_EXPLOSION_DYING_RIGHT_3    120
#define ACTOR_EXPLOSION_DYING_RIGHT_4    121
#define ACTOR_EXPLOSION_DYING_RIGHT_5    122
#define ACTOR_EXPLOSION_DYING_RIGHT_6    123

#define PROTA_SHOOTING_MACHINEGUN_LEFT_0 124
#define PROTA_SHOOTING_MACHINEGUN_RIGHT_0 125

#define OLDLADY_WALKING_LEFT_0           126
#define OLDLADY_WALKING_LEFT_1           127
#define OLDLADY_WALKING_LEFT_2           128
#define OLDLADY_WALKING_LEFT_3           129
#define OLDLADY_WALKING_RIGHT_0          130
#define OLDLADY_WALKING_RIGHT_1          131
#define OLDLADY_WALKING_RIGHT_2          132
#define OLDLADY_WALKING_RIGHT_3          133

#define OLDLADY_HITTING_LEFT_0           134
#define OLDLADY_HITTING_LEFT_1           135
#define OLDLADY_HITTING_LEFT_2           136
#define OLDLADY_HITTING_LEFT_3           137
#define OLDLADY_HITTING_LEFT_4           138
#define OLDLADY_HITTING_RIGHT_0          139
#define OLDLADY_HITTING_RIGHT_1          140
#define OLDLADY_HITTING_RIGHT_2          141
#define OLDLADY_HITTING_RIGHT_3          142
#define OLDLADY_HITTING_RIGHT_4          143

#define OLDLADY_DYING_LEFT_0             144
#define OLDLADY_DYING_LEFT_1             145
#define OLDLADY_DYING_LEFT_2             146
#define OLDLADY_DYING_LEFT_3             147
#define OLDLADY_DYING_RIGHT_0            148
#define OLDLADY_DYING_RIGHT_1            149
#define OLDLADY_DYING_RIGHT_2            150
#define OLDLADY_DYING_RIGHT_3            151

#define ENEMY2_RUN_LEFT_0                152
#define ENEMY2_RUN_LEFT_1                153
#define ENEMY2_RUN_LEFT_2                154
#define ENEMY2_RUN_LEFT_3                155
#define ENEMY2_RUN_LEFT_4                156
#define ENEMY2_RUN_LEFT_5                157
#define ENEMY2_RUN_RIGHT_0               158
#define ENEMY2_RUN_RIGHT_1               159
#define ENEMY2_RUN_RIGHT_2               160
#define ENEMY2_RUN_RIGHT_3               161
#define ENEMY2_RUN_RIGHT_4               162
#define ENEMY2_RUN_RIGHT_5               163

#define ENEMY2_ATTACKING_LEFT_0          164
#define ENEMY2_ATTACKING_LEFT_1          165
#define ENEMY2_ATTACKING_RIGHT_0         166
#define ENEMY2_ATTACKING_RIGHT_1         167

#define ENEMY2_DYING_LEFT_0              168
#define ENEMY2_DYING_LEFT_1              169
#define ENEMY2_DYING_LEFT_2              170
#define ENEMY2_DYING_LEFT_3              171
#define ENEMY2_DYING_LEFT_4              172
#define ENEMY2_DYING_RIGHT_0             173
#define ENEMY2_DYING_RIGHT_1             174
#define ENEMY2_DYING_RIGHT_2             175
#define ENEMY2_DYING_RIGHT_3             176
#define ENEMY2_DYING_RIGHT_4             177

#define DOCTOR_RUNNING_LEFT_0            178
#define DOCTOR_RUNNING_LEFT_1            179
#define DOCTOR_RUNNING_LEFT_2            180
#define DOCTOR_RUNNING_LEFT_3            181
#define DOCTOR_RUNNING_LEFT_4            182
#define DOCTOR_RUNNING_LEFT_5            183
#define DOCTOR_RUNNING_RIGHT_0           184
#define DOCTOR_RUNNING_RIGHT_1           185
#define DOCTOR_RUNNING_RIGHT_2           186
#define DOCTOR_RUNNING_RIGHT_3           187
#define DOCTOR_RUNNING_RIGHT_4           188
#define DOCTOR_RUNNING_RIGHT_5           189

#define DOCTOR_CATCHING_DEAD_LEFT_0      190
#define DOCTOR_CATCHING_DEAD_LEFT_1      191
#define DOCTOR_CATCHING_DEAD_LEFT_2      192
#define DOCTOR_CATCHING_DEAD_LEFT_3      193
#define DOCTOR_CATCHING_DEAD_LEFT_4      194
#define DOCTOR_CATCHING_DEAD_LEFT_5      195
#define DOCTOR_CATCHING_DEAD_RIGHT_0     196
#define DOCTOR_CATCHING_DEAD_RIGHT_1     197
#define DOCTOR_CATCHING_DEAD_RIGHT_2     198
#define DOCTOR_CATCHING_DEAD_RIGHT_3     199
#define DOCTOR_CATCHING_DEAD_RIGHT_4     200
#define DOCTOR_CATCHING_DEAD_RIGHT_5     201

#define POLI_RUNNING_LEFT_0              202
#define POLI_RUNNING_LEFT_1              203
#define POLI_RUNNING_LEFT_2              204
#define POLI_RUNNING_LEFT_3              205
#define POLI_RUNNING_LEFT_4              206
#define POLI_RUNNING_LEFT_5              207
#define POLI_RUNNING_RIGHT_0             208
#define POLI_RUNNING_RIGHT_1             209
#define POLI_RUNNING_RIGHT_2             210
#define POLI_RUNNING_RIGHT_3             211
#define POLI_RUNNING_RIGHT_4             212
#define POLI_RUNNING_RIGHT_5             213

#define POLI_SHOTTING_LEFT_0             214
#define POLI_SHOTTING_LEFT_1             215
#define POLI_SHOTTING_LEFT_2             216
#define POLI_SHOTTING_RIGHT_0            217
#define POLI_SHOTTING_RIGHT_1            218
#define POLI_SHOTTING_RIGHT_2            219

#define POLI_DYING_LEFT_0                220
#define POLI_DYING_LEFT_1                221
#define POLI_DYING_LEFT_2                222
#define POLI_DYING_LEFT_3                223
#define POLI_DYING_LEFT_4                224
#define POLI_DYING_RIGHT_0               225
#define POLI_DYING_RIGHT_1               226
#define POLI_DYING_RIGHT_2               227
#define POLI_DYING_RIGHT_3               228
#define POLI_DYING_RIGHT_4               229

#define TELE_NEW_0                       230
#define TELE_BROKEN_0                    231

#define CHAIR_NEW_0                      232
#define CHAIR_BROKEN_0                   233

#define TABLE_NEW_0                      234
#define TABLE_BROKEN_0                   235

#define BOSS_SITTING_0                   236
#define BOSS_IS_BEEN_SHOT_0              237

#define PROTA_OUTOFAMMO_0                238
#define PROTA_OUTOFAMMO_1                239

#define ITEM_BAZOOKA_0                   240
#define ITEM_GUN_0                       241
#define ITEM_MACHINEGUN_0                242
#define ITEM_SHOTGUN_0                   243
#define ITEM_ARMOR_0                     244
#define ITEM_AIDKIT_0                    245
#define ITEM_PLUNGER_0                   246
// !!!!!!!!! WARNING !!!!!!!!! there is a scene missing!
#define PROTA_BULLSEYE_0            248
#define FINALBOSS_WALK_0            249
#define FINALBOSS_WALK_1            250
#define FINALBOSS_SHOOT_0           251  

/// END SPRITE SCENES -----------------------

// Directions 0=Left, 1=Right
#define ACTOR_LEFT 0
#define ACTOR_RIGHT 1

#define ACTOR_PROTA_ID 1
#define ACTOR_ENEMY0_ID 2
#define ACTOR_ENEMY1_ID 3
#define ACTOR_MILADY_ID 4
#define ACTOR_OLDLADY_ID 5
#define ACTOR_ENEMY2_ID 6
#define ACTOR_POLI_ID 7
#define ACTOR_TELE_ID 8
#define ACTOR_CHAIR_ID 9
#define ACTOR_TABLE_ID 10
#define ACTOR_BOSS0_ID 11
#define ACTOR_ITEM_ID 12
#define ACTOR_EXPLOSION_ID 13
#define ACTOR_DOCTOR_ID 14
#define ACTOR_FINALBOSS_ID 15
#define ACTOR_PROTA_BULLSEYE_ID 16

#define NO_STATUS 0
#define GENERIC_BAU_STATUS 0

#define NUMBER_OF_SPRITE_SCENES 252
#define ACTOR_LOWER_STREET_MIN 32 + 8
#define ACTOR_UPPER_STREET_MAX 64 + 32 + 16

extern Actor actorList[MAX_NUMBER_ACTORS];
extern SpriteInfo spriteInfoList[NUMBER_OF_SPRITE_SCENES];
// SpriteId, Life, CollisionCfg, LogicUpdate, KillLogic, UpdateScenes
extern ActorInitDefault actorDefaultByType[17];
extern unsigned char hittableActorsByActor[16 * 9];

#endif
