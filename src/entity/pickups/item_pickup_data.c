#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F3F80 in DAT/ST2BT.BIN */
int16_t g_itemPickupRanges[4] = { 64, 24, 128, 0 };

/* 0x800F3F64 in DAT/ST2BT.BIN */
CollisionShape g_scatteredPieceCollisionShape = { -32, 32, -32, 32, -32, 32 };
