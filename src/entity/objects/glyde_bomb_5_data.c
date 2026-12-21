#include "collision_shape.h"
#include "state_tables.h"

/* 0x80104F58 in DAT/ST15T.BIN */
CollisionShape g_glydeBombCollisionShape = { -20, 20, -20, 20, -20, 20 };

/* 0x80104F64 in DAT/ST15T.BIN */
CollisionCylinder g_glydeBombExtraCollisionShapes[1] = {
    { 0, 0, 0, 48, -160, 64 },
};
