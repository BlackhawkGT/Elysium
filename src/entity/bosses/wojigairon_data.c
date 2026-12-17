#include "entity_helpers.h"
#include "state_tables.h"
#include "boss_master_tables2.h"
#include "golbesh_steps.h"
#include "game_functions.h"
#include "cell_area.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Wojigairon_Variant1_RemoveActor(struct Actor *self);
void RemoveActorState(struct Actor *self);
void Wojigairon_Variant1_RunStep(Actor *self);
void Wojigairon_Init(Actor *self);
void Wojigairon_Fight(Actor *self);
void Wojigairon_SparkAfterDefeat(Actor *self);

/* 0x800F2458 in DAT/ST45T.BIN */
ActorFunc g_wojigaironStates[] = {
    Wojigairon_Init,
    Wojigairon_Fight,
    RemoveActorState,
    Wojigairon_SparkAfterDefeat,
};

void Wojigairon_Variant1_Init(Actor *self);
void Wojigairon_SaulKadaWindows_Variant2_Init(Actor *self);
void Wojigairon_SaulKadaWindows_Variant2_RunStepWithHitSpheres(Actor *self);

/* 0x800F6888 in DAT/ST3302T.BIN */
ActorFunc g_wojigaironVariant1States[] = {
    Wojigairon_Variant1_Init,
    Wojigairon_Variant1_RunStep,
    Wojigairon_Variant1_RemoveActor,
};

/* 0x800FB24C */
ActorFunc g_wojigaironWindowsStates[] = {
    Wojigairon_SaulKadaWindows_Variant2_Init,
    Wojigairon_SaulKadaWindows_Variant2_RunStepWithHitSpheres,
    RemoveActorState,
};

void Wojigairon_Variant1_ActInCutscene(Actor *self);
void Wojigairon_Variant2_Init(Actor *self);
void Wojigairon_Variant2_RunStep(Actor *self);
void Wojigairon_Variant2_ActInCutscene(Actor *self);
void Wojigairon_RemoveActorState();

/* 0x800F6894 in DAT/ST3302T.BIN */
ActorFunc g_wojigaironVariant1Steps[] = {
    DoNothing,
    Wojigairon_Variant1_ActInCutscene,
};

/* 0x800F68B4 in DAT/ST3302T.BIN */
ActorFunc g_wojigaironVariant2States[] = {
    Wojigairon_Variant2_Init,
    Wojigairon_Variant2_RunStep,
    Wojigairon_RemoveActorState,
};

/* 0x800F68C0 in DAT/ST3302T.BIN */
ActorFunc g_wojigaironVariant2Steps[] = {
    Wojigairon_Variant2_ActInCutscene,
};

/* 0x800F244C */
CollisionCylinder g_wojigaironMotherZoneCExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F66D0 in DAT/ST3302T.BIN */
CollisionShape g_wojigaironCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F66DC */
CollisionCylinder g_wojigaironExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F66F8 in DAT/ST3302T.BIN */
uint8_t g_wojigaironStatsRows[4] = {
    0,
    0,
    1,
    0,
};

/* 0x800F6724 in DAT/ST3302T.BIN */
CellArea g_wojigaironArenaCells[19] = {
    { -5, -6, 10, 10 }, { -9, -10, 4, 4 }, { -5, -10, 10, 4 }, { 5, -10, 4, 4 }, { -9, -6, 4, 10 },
    { 5, -6, 4, 10 },   { -9, 4, 4, 4 },   { -5, 4, 10, 4 },   { 5, 4, 4, 4 },   { -6, -7, 12, 12 },
    { 0, -8, 0, -11 },  { 0, -2, 0, -11 }, { 0, 8, 0, -11 },   { 0, -8, 0, 4 },  { 0, -8, 0, 2 },
    { 0, -8, 0, 6 },    { 0, 0, 0, 6 },    { 0, 8, 0, 6 },     { 0, 8, 0, -2 },
};

/* 0x800F6808 in DAT/ST3302T.BIN */
uint8_t g_wojigaironContactAnimations[8][2] = {
    { 28, 29 }, { 27, 27 }, { 38, 38 }, { 4, 5 }, { 0, 0 }, { 13, 14 }, { 12, 12 }, { 0, 0 },
};

/* 0x800F6818 in DAT/ST3302T.BIN */
int16_t g_wojigaironWaypoints[22] = {
    -3072, 2048, -1536, 2560, 1536,  2560, 3072,  2560,  3072,  1024,  3072,
    -1024, 3072, -3584, 1536, -3584, -512, -3584, -2560, -3584, -3072, -1024,
};

/* 0x800F689C */
CollisionShape g_wojigaironVariant2CollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F68A8 */
CollisionCylinder g_wojigaironVariant2ExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800FB2C8 */
uint8_t g_wojigaironSideAnimations[4][2] = {
    { 28, 29 },
    { 27, 27 },
    { 16, 16 },
    { 4, 5 },
};

/* 0x800FB2D0 */
int16_t g_wojigaironShardSpread[32] = {
    256, 32, 128, -32, 64, 48, 32,  96,  -256, -64,  -144, 128, -64, -64, -32, 80,
    304, 64, 112, -80, 16, 48, 144, 128, -192, -120, -224, 128, -64, -64, 0,   128,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_wojigairon_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_wojigaironShardSpread, sizeof(g_wojigaironShardSpread)},
    {"DAT/ST26T.BIN", (void *)&g_wojigaironSideAnimations, sizeof(g_wojigaironSideAnimations)},
    {"DAT/ST26T.BIN", (void *)&g_wojigaironWindowsStates, sizeof(g_wojigaironWindowsStates)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironArenaCells, sizeof(g_wojigaironArenaCells)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironCollisionShape, sizeof(g_wojigaironCollisionShape)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironContactAnimations, sizeof(g_wojigaironContactAnimations)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironExtraCollisionShapes, sizeof(g_wojigaironExtraCollisionShapes)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironStates, sizeof(g_wojigaironStates)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironStatsRows, sizeof(g_wojigaironStatsRows)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironVariant1States, sizeof(g_wojigaironVariant1States)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironVariant1Steps, sizeof(g_wojigaironVariant1Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironVariant2CollisionShape, sizeof(g_wojigaironVariant2CollisionShape)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironVariant2ExtraCollisionShapes, sizeof(g_wojigaironVariant2ExtraCollisionShapes)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironVariant2States, sizeof(g_wojigaironVariant2States)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironVariant2Steps, sizeof(g_wojigaironVariant2Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironWaypoints, sizeof(g_wojigaironWaypoints)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironArenaCells, sizeof(g_wojigaironArenaCells)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironCollisionShape, sizeof(g_wojigaironCollisionShape)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironContactAnimations, sizeof(g_wojigaironContactAnimations)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironExtraCollisionShapes, sizeof(g_wojigaironExtraCollisionShapes)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironStates, sizeof(g_wojigaironStates)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironStatsRows, sizeof(g_wojigaironStatsRows)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironVariant1States, sizeof(g_wojigaironVariant1States)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironVariant1Steps, sizeof(g_wojigaironVariant1Steps)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironVariant2CollisionShape, sizeof(g_wojigaironVariant2CollisionShape)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironVariant2ExtraCollisionShapes, sizeof(g_wojigaironVariant2ExtraCollisionShapes)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironVariant2States, sizeof(g_wojigaironVariant2States)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironVariant2Steps, sizeof(g_wojigaironVariant2Steps)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironWaypoints, sizeof(g_wojigaironWaypoints)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironArenaCells, sizeof(g_wojigaironArenaCells)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironCollisionShape, sizeof(g_wojigaironCollisionShape)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironContactAnimations, sizeof(g_wojigaironContactAnimations)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironMotherZoneCExtraCollisionShapes, sizeof(g_wojigaironMotherZoneCExtraCollisionShapes)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironStates, sizeof(g_wojigaironStates)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironStatsRows, sizeof(g_wojigaironStatsRows)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironWaypoints, sizeof(g_wojigaironWaypoints)},
    {0},
};
