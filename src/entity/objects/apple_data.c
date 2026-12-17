#include "game_functions.h"
#include "game_globals.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

void Apple_Init(Model *self);
void Apple_CarryUntilThrown(Model *self);

/* 0x800F56F4 in DAT/ST21T.BIN */
ModelFunc g_appleStates[] = {
    Apple_Init,
    Apple_FallAndBounce,
    Apple_CarryUntilThrown,
    RemoveModelState,
};

/* 0x800F56DC in DAT/ST21T.BIN */
CollisionShape g_appleCollisionShape = { -32, 32, -64, 0, -32, 32 };

/* 0x800F56E8 in DAT/ST21T.BIN */
CollisionCylinder g_appleExtraCollisionShapes[1] = {
    { 0, 0, 0, 48, -48, 48 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_apple_data[] = {
    {"DAT/ST21T.BIN", (void *)&g_appleCollisionShape, sizeof(g_appleCollisionShape)},
    {"DAT/ST21T.BIN", (void *)&g_appleExtraCollisionShapes, sizeof(g_appleExtraCollisionShapes)},
    {"DAT/ST21T.BIN", (void *)&g_appleStates, sizeof(g_appleStates)},
    {"DAT/ST22T.BIN", (void *)&g_appleCollisionShape, sizeof(g_appleCollisionShape)},
    {"DAT/ST22T.BIN", (void *)&g_appleExtraCollisionShapes, sizeof(g_appleExtraCollisionShapes)},
    {"DAT/ST22T.BIN", (void *)&g_appleStates, sizeof(g_appleStates)},
    {0},
};
