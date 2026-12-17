#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void SpinningBladeTrap_Init(Model *self);
void SpinningBladeTrap_SlideBackAndForth(Model *self);

/* 0x80105298 in DAT/ST13T.BIN */
ModelFunc g_spinningBladeTrapStates[] = {
    SpinningBladeTrap_Init,
    SpinningBladeTrap_SlideBackAndForth,
};

/* 0x80105288 in DAT/ST13T.BIN */
CollisionShape g_spinningBladeTrapCollisionShape = { -128, 128, -32, 32, -128, 128 };

/* 0x80105294 in DAT/ST13T.BIN */
/* Each variant has a top speed and an acceleration. */
int16_t g_spinningBladeTrapSpeeds[1][2] = {
    { 512, 48 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_spinning_blade_trap_data[] = {
    {"DAT/ST13T.BIN", (void *)&g_spinningBladeTrapCollisionShape, sizeof(g_spinningBladeTrapCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_spinningBladeTrapSpeeds, sizeof(g_spinningBladeTrapSpeeds)},
    {"DAT/ST13T.BIN", (void *)&g_spinningBladeTrapStates, sizeof(g_spinningBladeTrapStates)},
    {"DAT/ST14T.BIN", (void *)&g_spinningBladeTrapCollisionShape, sizeof(g_spinningBladeTrapCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_spinningBladeTrapSpeeds, sizeof(g_spinningBladeTrapSpeeds)},
    {"DAT/ST14T.BIN", (void *)&g_spinningBladeTrapStates, sizeof(g_spinningBladeTrapStates)},
    {0},
};
