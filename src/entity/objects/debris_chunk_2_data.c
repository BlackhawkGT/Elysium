#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FCE78 in DAT/ST1D01T.BIN */
CollisionShape g_debrisChunkCollisionBounds = { -64, 64, -64, 64, -64, 64 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_debris_chunk_2_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkCollisionBounds, sizeof(g_debrisChunkCollisionBounds)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkCollisionBounds, sizeof(g_debrisChunkCollisionBounds)},
    {"DAT/ST2DT.BIN", (void *)&g_debrisChunkCollisionBounds, sizeof(g_debrisChunkCollisionBounds)},
    {0},
};
