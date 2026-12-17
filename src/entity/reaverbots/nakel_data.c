#include "entity_helpers.h"
#include "nakel.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Nakel_Init(Actor *self);
void Nakel_Fight(Actor *self);
void Nakel_SwimSubmerged(Actor *self);
void Nakel_RiseToSurface(Actor *self);
void Nakel_SpinAndFire(Actor *self);
void Nakel_DiveUnder(Actor *self);
void Nakel_RiseToSwimDepth(Actor *self);
void Nakel_LeapAcross(Actor *self);
void Nakel_BreakApart(Actor *self);
void Nakel_SinkToBottom(Actor *self);
void Nakel_WaitForPlayer(Actor *self);

/* 0x801006EC in DAT/ST27T.BIN */
ActorFunc g_nakelStates[] = {
    Nakel_Init,
    Nakel_Fight,
    RemoveActorState,
};

/* 0x801006F8 in DAT/ST27T.BIN */
ActorFunc g_nakelFightSteps[] = {
    Nakel_SwimSubmerged, Nakel_RiseToSurface, Nakel_SpinAndFire,  Nakel_DiveUnder,     Nakel_RiseToSwimDepth,
    Nakel_LeapAcross,    Nakel_BreakApart,    Nakel_SinkToBottom, Nakel_WaitForPlayer,
};

/* 0x800FAF14 */
CollisionCylinder g_nakelSaulKadaRuinsEExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x801006D4 in DAT/ST27T.BIN */
CollisionShape g_nakelCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x801006E0 */
CollisionCylinder g_nakelExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x80100784 in DAT/ST27T.BIN */
int16_t g_nakelPoseRise[30] = {
    14, 42, 71, 98, 128, 13, 14, 13, 14, 13, 14, 13, 14, 13, 14,
    13, 14, 13, 14, 13,  14, 13, 14, 13, 14, 13, 14, 13, 14, 13,
};

/* 0x801007C0 in DAT/ST27T.BIN */
int16_t g_nakelPoseAdvance[30] = {
    -37, -28, -21, -12, -5,  -1,  -6,  -8,  -13, -15, -20, -22, -27, -30, -34,
    -37, -41, -44, -98, -99, -98, -99, -98, -99, -98, -99, -98, -99, -98, -99,
};

/* 0x801007FC in DAT/ST27T.BIN */
uint16_t g_nakelLeapAcrossFrameMoveY[50] = {
    65482, 65487, 65491, 65495, 65500, 65504, 65508, 65513, 65517, 65521, 65526, 65530, 65534, 2,  8,  13, 19,
    23,    29,    35,    40,    44,    47,    47,    47,    47,    47,    47,    47,    47,    47, 47, 47, 47,
    47,    47,    47,    47,    47,    47,    47,    47,    47,    47,    47,    47,    47,    47, 47, 47,
};

/* 0x80100860 in DAT/ST27T.BIN */
uint16_t g_nakelLeapAcrossFrameMoveZ[50] = {
    65495, 65494, 65495, 65494, 65495, 65494, 65495, 65484, 65484, 65484, 65484, 65482, 65482,
    65482, 65482, 65482, 65482, 65482, 65488, 65489, 65488, 65489, 65488, 65495, 65495, 65495,
    65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495,
    65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495, 65495,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_nakel_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_nakelCollisionShape, sizeof(g_nakelCollisionShape)},
    {"DAT/ST27T.BIN", (void *)&g_nakelExtraCollisionShapes, sizeof(g_nakelExtraCollisionShapes)},
    {"DAT/ST27T.BIN", (void *)&g_nakelFightSteps, sizeof(g_nakelFightSteps)},
    {"DAT/ST27T.BIN", (void *)&g_nakelLeapAcrossFrameMoveY, sizeof(g_nakelLeapAcrossFrameMoveY)},
    {"DAT/ST27T.BIN", (void *)&g_nakelLeapAcrossFrameMoveZ, sizeof(g_nakelLeapAcrossFrameMoveZ)},
    {"DAT/ST27T.BIN", (void *)&g_nakelPoseAdvance, sizeof(g_nakelPoseAdvance)},
    {"DAT/ST27T.BIN", (void *)&g_nakelPoseRise, sizeof(g_nakelPoseRise)},
    {"DAT/ST27T.BIN", (void *)&g_nakelStates, sizeof(g_nakelStates)},
    {"DAT/ST34T.BIN", (void *)&g_nakelCollisionShape, sizeof(g_nakelCollisionShape)},
    {"DAT/ST34T.BIN", (void *)&g_nakelFightSteps, sizeof(g_nakelFightSteps)},
    {"DAT/ST34T.BIN", (void *)&g_nakelLeapAcrossFrameMoveY, sizeof(g_nakelLeapAcrossFrameMoveY)},
    {"DAT/ST34T.BIN", (void *)&g_nakelLeapAcrossFrameMoveZ, sizeof(g_nakelLeapAcrossFrameMoveZ)},
    {"DAT/ST34T.BIN", (void *)&g_nakelPoseAdvance, sizeof(g_nakelPoseAdvance)},
    {"DAT/ST34T.BIN", (void *)&g_nakelPoseRise, sizeof(g_nakelPoseRise)},
    {"DAT/ST34T.BIN", (void *)&g_nakelSaulKadaRuinsEExtraCollisionShapes, sizeof(g_nakelSaulKadaRuinsEExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_nakelStates, sizeof(g_nakelStates)},
    {0},
};
