#include "boss_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Janfoden_Init(Actor *self);
void Janfoden_RunStep(Actor *self);
void Janfoden_Die(Actor *self);
void Mirumijee_Despawn(Actor *self);

/* 0x80103970 in DAT/ST2FT.BIN */
/* 0x80106CB8 in DAT/ST28T.BIN */
ActorFunc g_janfodenStates[] = {
    Janfoden_Init,
    Janfoden_RunStep,
    Janfoden_Die,
    Mirumijee_Despawn,
};

/* 0x80103950 in DAT/ST2FT.BIN */
uint8_t g_janfodenVariant0Animations[12] = {
    9, 10, 11, 12, 13, 14, 15, 18, 19, 16, 17, 0,
};

/* 0x8010395C in DAT/ST2FT.BIN */
uint8_t g_janfodenVariant1Animations[12] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0, 0,
};

/* 0x80103968 in DAT/ST2FT.BIN */
/* 0x80106CB0 in DAT/ST28T.BIN */
uint8_t *g_janfodenAnimations[2] = {
    g_janfodenVariant0Animations,
    g_janfodenVariant1Animations,
};

/* 0x80106C8C in DAT/ST28T.BIN */
CollisionShape g_janfodenCollisionShape = { -312, 312, -6, 0, -704, 5047 };

/* 0x80106CC8 in DAT/ST28T.BIN */
int16_t g_janfodenUnitSpots[6] = {
    -24, -143, -534, 24, -143, -534,
};

/* 0x80106CE8 in DAT/ST28T.BIN */
uint8_t g_janfodenAttackSteps[40] = {
    4,  5, 6, 1, 2,  3, 0,   0,   40, 0, 166, 255, 0,   0,   0,   0,   196, 255, 192, 255,
    60, 0, 0, 0, 90, 0, 156, 255, 0,  0, 0,   0,   156, 255, 236, 255, 60,  0,   0,   0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_janfoden_data[] = {
    {"DAT/ST28T.BIN", (void *)&g_janfodenAnimations, sizeof(g_janfodenAnimations)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenAttackSteps, sizeof(g_janfodenAttackSteps)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenCollisionShape, sizeof(g_janfodenCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenStates, sizeof(g_janfodenStates)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenUnitSpots, sizeof(g_janfodenUnitSpots)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenVariant0Animations, sizeof(g_janfodenVariant0Animations)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenVariant1Animations, sizeof(g_janfodenVariant1Animations)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenAnimations, sizeof(g_janfodenAnimations)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenAttackSteps, sizeof(g_janfodenAttackSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenCollisionShape, sizeof(g_janfodenCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenStates, sizeof(g_janfodenStates)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenUnitSpots, sizeof(g_janfodenUnitSpots)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenVariant0Animations, sizeof(g_janfodenVariant0Animations)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenVariant1Animations, sizeof(g_janfodenVariant1Animations)},
    {0},
};
