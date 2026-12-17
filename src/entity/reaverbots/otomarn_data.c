#include "effect_functions.h"
#include "otomarn_states.h"
#include "reaverbot_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

void Otomarn_Init(Model *self);
void Otomarn_Emerge(Model *self);
void Otomarn_RunSwimSteps(Model *self);
void Otomarn_RunCarriedSteps(Model *self);
void Otomarn_ExplodeAndDropPickups(Model *self);
void Otomarn_WiggleWhileCarried(Model *self);

/* 0x8010753C in DAT/ST14T.BIN */
ModelFunc g_otomarnStates[] = {
    Otomarn_Init, Otomarn_Emerge, Otomarn_RunSwimSteps, Otomarn_RunCarriedSteps, Otomarn_ExplodeAndDropPickups,
};

/* 0x8010755C in DAT/ST14T.BIN */
ModelFunc g_otomarnCarriedSteps[] = {
    Otomarn_WiggleWhileCarried,
    Otomarn_FlyWhenThrown,
    Otomarn_FallAfterDrop,
};

/* 0x80107574 in DAT/ST14T.BIN */
CollisionCylinder g_otomarnExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, -16 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_otomarn_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_otomarnCarriedSteps, sizeof(g_otomarnCarriedSteps)},
    {"DAT/ST14T.BIN", (void *)&g_otomarnExtraCollisionShapes, sizeof(g_otomarnExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_otomarnStates, sizeof(g_otomarnStates)},
    {"DAT/ST43T.BIN", (void *)&g_otomarnCarriedSteps, sizeof(g_otomarnCarriedSteps)},
    {"DAT/ST43T.BIN", (void *)&g_otomarnExtraCollisionShapes, sizeof(g_otomarnExtraCollisionShapes)},
    {"DAT/ST43T.BIN", (void *)&g_otomarnStates, sizeof(g_otomarnStates)},
    {0},
};
