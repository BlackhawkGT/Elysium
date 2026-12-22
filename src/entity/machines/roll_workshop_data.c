#include "collision_shape.h"
#include "game_functions.h"
#include "roll_workshop.h"
#include "state_tables.h"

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
