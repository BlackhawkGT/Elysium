#include "collision_shape.h"
#include "state_tables.h"

/* 0x80101734 in DAT/ST41T.BIN */
CollisionShape g_harinShotCollisionShapes[3] = {
    { -60, 60, -120, 0, -60, 60 },
    { -50, 50, -100, 0, -50, 50 },
    { -50, 50, -100, 0, -50, 50 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_harin_shot_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_harinShotCollisionShapes, sizeof(g_harinShotCollisionShapes)},
    {"DAT/ST42T.BIN", (void *)&g_harinShotCollisionShapes, sizeof(g_harinShotCollisionShapes)},
    {0},
};
