#include "collision_shape.h"
#include "state_tables.h"

/* 0x80104F58 in DAT/ST15T.BIN */
CollisionShape g_glydeBombCollisionShape = { -20, 20, -20, 20, -20, 20 };

/* 0x80104F64 in DAT/ST15T.BIN */
CollisionCylinder g_glydeBombExtraCollisionShapes[1] = {
    { 0, 0, 0, 48, -160, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_glyde_bomb_5_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_glydeBombCollisionShape, sizeof(g_glydeBombCollisionShape)},
    {"DAT/ST15T.BIN", (void *)&g_glydeBombExtraCollisionShapes, sizeof(g_glydeBombExtraCollisionShapes)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeBombCollisionShape, sizeof(g_glydeBombCollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeBombExtraCollisionShapes, sizeof(g_glydeBombExtraCollisionShapes)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeBombCollisionShape, sizeof(g_glydeBombCollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeBombExtraCollisionShapes, sizeof(g_glydeBombExtraCollisionShapes)},
    {"DAT/ST18T.BIN", (void *)&g_glydeBombCollisionShape, sizeof(g_glydeBombCollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_glydeBombExtraCollisionShapes, sizeof(g_glydeBombExtraCollisionShapes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeBombCollisionShape, sizeof(g_glydeBombCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeBombExtraCollisionShapes, sizeof(g_glydeBombExtraCollisionShapes)},
    {"DAT/ST30T.BIN", (void *)&g_glydeBombCollisionShape, sizeof(g_glydeBombCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_glydeBombExtraCollisionShapes, sizeof(g_glydeBombExtraCollisionShapes)},
    {0},
};
