#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FA334 */
CollisionShape g_klaymoorProjectileCollisionShape = { -30, 30, -30, 30, -30, 30 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_klaymoor_projectile_3_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileCollisionShape, sizeof(g_klaymoorProjectileCollisionShape)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileCollisionShape, sizeof(g_klaymoorProjectileCollisionShape)},
    {0},
};
