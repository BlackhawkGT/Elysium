#include "game_functions.h"
#include "roll_workshop.h"
#include "state_tables.h"
#include "collision_shape.h"

void RollWorkshop_Init(Model *self);

/* 0x800FFD1C in DAT/ST1902T.BIN */
ModelFunc g_rollWorkshopStates[] = {
    RollWorkshop_Init,
    DoNothing,
};

/* 0x800FFD10 */
CollisionCylinder g_rollWorkshopExtraCollisionShapes[1] = {
    { 0, 0, 0, 16, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_roll_workshop_data[] = {
    {"DAT/ST1902T.BIN", (void *)&g_rollWorkshopExtraCollisionShapes, sizeof(g_rollWorkshopExtraCollisionShapes)},
    {"DAT/ST1902T.BIN", (void *)&g_rollWorkshopStates, sizeof(g_rollWorkshopStates)},
    {"DAT/ST19T.BIN", (void *)&g_rollWorkshopExtraCollisionShapes, sizeof(g_rollWorkshopExtraCollisionShapes)},
    {"DAT/ST19T.BIN", (void *)&g_rollWorkshopStates, sizeof(g_rollWorkshopStates)},
    {0},
};
