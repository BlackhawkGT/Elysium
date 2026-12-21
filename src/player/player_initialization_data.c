#include "collision_shape.h"
#include "state_tables.h"

/* 0x800DC598 */
CollisionShape g_playerDefaultCollisionShape = { -32, 32, -176, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_player_player_initialization_data[] = {
    {"COMMON/GAME.BIN", &g_playerDefaultCollisionShape, sizeof(g_playerDefaultCollisionShape)},
    {0},
};
