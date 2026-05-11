#include "sprites.h"
#include <stdio.h>
#include <stdlib.h>

static unsigned char Prota_Dying_Scenes[40 * 400];
static unsigned char Prota_Running_Shooting_Scenes[31 * 800];
static unsigned char Prota_Running_Shooting_Gun_Bazooka_Scenes[30 * 1080];

static unsigned char Enemy0_Dying_Scenes[40 * 400];
static unsigned char Enemy0_Running_Shooting_Scenes[31 * 400];

static unsigned char Enemy1_Dying_Scenes[40 * 400];
static unsigned char Enemy1_Walking_Hitting_Scenes[31 * 640];

static unsigned char Milady_Walking_RaisingSkirt_Scenes[20 * 456];

static unsigned char Actor_Explosion_Dying_Scenes[40 * 560];

static unsigned char OldLady_Dying_Scenes[39 * 192];
static unsigned char OldLady_Walking_Hitting_Scenes[28 * 630];

static unsigned char Enemy2_Dying_Scenes[40 * 400];
static unsigned char Enemy2_Running_Attacking_Scenes[28 * 640];

static unsigned char Doctor_Running_Catching_Scenes[29 * 960];

static unsigned char Poli_Dying_Scenes[40 * 400];

static unsigned char Poli_Running_Shooting_Scenes[30 * 720];

static unsigned char Tele_New_Broken_Scenes[27 * 62];

static unsigned char Chair_New_Broken_Scenes[24 * 46];

static unsigned char Table_New_Broken_Scenes[38 * 66];

static unsigned char Boss_Sitting_Dying_Scenes[38 * 80];

static unsigned char CollectableItems[32 * 128];

static unsigned char FinalBoss_Scenes[40 * 160];

static CollisionBoxInfo commonShape = {0, 0, 15, 20};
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

static void loadFile(char *filename, unsigned char *dest)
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
