#include "collision_shape.h"
#include "state_tables.h"

/* 0x800F3F64 in DAT/ST2BT.BIN */
CollisionShape g_scatteredPieceCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_item_pickup_2_data[] = {
    {"DAT/ST2BT.BIN", (void *)&g_scatteredPieceCollisionShape, sizeof(g_scatteredPieceCollisionShape)},
    {"DAT/ST3BT.BIN", (void *)&g_scatteredPieceCollisionShape, sizeof(g_scatteredPieceCollisionShape)},
    {0},
};
