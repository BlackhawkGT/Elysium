#include "collision_shape.h"
#include "state_tables.h"

/* 0x801028FC */
CollisionShape g_glydesBaseGateKeyCollisionShape = { -16, 16, -32, 32, -4, 4 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_glydes_base_gate_key_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseGateKeyCollisionShape, sizeof(g_glydesBaseGateKeyCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseGateKeyCollisionShape, sizeof(g_glydesBaseGateKeyCollisionShape)},
    {0},
};
