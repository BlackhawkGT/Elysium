#include "ganburi_callbacks.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Ganburi_Init(Actor *self);
void Ganburi_RunStep(Actor *self);
void Ganburi_Die(Actor *self);
void Ganburi_Despawn(Actor *self);

/* 0x80101300 in DAT/ST41T.BIN */
ActorFunc g_ganburiStates[] = {
    Ganburi_Init,
    Ganburi_RunStep,
    Ganburi_Die,
    Ganburi_Despawn,
};

void Ganburi_WaitForPlayer(Actor *self);
void Ganburi_LaunchLimbs(Actor *self);
void Ganburi_FinishTakingBackLimbs(Actor *self);

/* 0x8010131C in DAT/ST41T.BIN */
ActorFunc g_ganburiSteps[] = {
    Ganburi_WaitForPlayer,
    Ganburi_LaunchLimbs,
    Ganburi_FinishTakingBackLimbs,
};

/* 0x801012E0 in DAT/ST41T.BIN */
CollisionShape g_ganburiCollisionShape = { -64, 64, -128, 0, -32, 32 };

/* 0x801012EC in DAT/ST41T.BIN */
uint16_t g_ganburiAliveFlags[10] = {
    0x684, 0x685, 0x686, 0x715, 0x688, 0x684, 0x685, 0x686, 0x687, 0x688,
};

/* 0x80101310 in DAT/ST41T.BIN */
int16_t g_ganburiUnitPositions[6] = {
    0, -148, -18, 0, -121, -22,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_ganburi_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_ganburiAliveFlags, sizeof(g_ganburiAliveFlags)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiCollisionShape, sizeof(g_ganburiCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiStates, sizeof(g_ganburiStates)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiSteps, sizeof(g_ganburiSteps)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiUnitPositions, sizeof(g_ganburiUnitPositions)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiAliveFlags, sizeof(g_ganburiAliveFlags)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiCollisionShape, sizeof(g_ganburiCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiStates, sizeof(g_ganburiStates)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiSteps, sizeof(g_ganburiSteps)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiUnitPositions, sizeof(g_ganburiUnitPositions)},
    {0},
};
