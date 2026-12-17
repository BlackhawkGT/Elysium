#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "game_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

void Stalactite_Variant1_Init(Model *self);
void Stalactite_Variant1_RunStep(Model *self);

/* 0x800F6964 in DAT/ST3302T.BIN */
ModelFunc g_stalactiteVariant1States[] = {
    Stalactite_Variant1_Init,
    Stalactite_Variant1_RunStep,
    RemoveModelState,
};

void Stalactite_Init(Model *self);
void Stalactite_RunStep(Model *self);

/* 0x80100EA0 */
ModelFunc g_stalactiteStates[] = {
    Stalactite_Init,
    Stalactite_RunStep,
    RemoveModelState,
};

/* 0x800F6958 */
CollisionShape g_stalactiteCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_stalactite_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_stalactiteStates, sizeof(g_stalactiteStates)},
    {"DAT/ST3302T.BIN", (void *)&g_stalactiteCollisionShape, sizeof(g_stalactiteCollisionShape)},
    {"DAT/ST3302T.BIN", (void *)&g_stalactiteVariant1States, sizeof(g_stalactiteVariant1States)},
    {"DAT/ST33T.BIN", (void *)&g_stalactiteCollisionShape, sizeof(g_stalactiteCollisionShape)},
    {"DAT/ST33T.BIN", (void *)&g_stalactiteVariant1States, sizeof(g_stalactiteVariant1States)},
    {0},
};
