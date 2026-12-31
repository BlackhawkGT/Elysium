#include "collision_shape.h"
#include "state_tables.h"

/* 0x801081BC in DAT/ST12T.BIN */
struct CollisionShape g_golbeshStatusSprayCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x800FB8B4 in DAT/ST36T.BIN */
CollisionShape g_golbeshSprayShotCollisionShape = { -16, 16, -16, 0, -16, 16 };
