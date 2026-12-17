#include "collision_shape.h"
#include "hit_record.h"
#include "state_tables.h"

/* 0x80101428 */
CollisionShape g_thrownGoodsCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x80101808 */
HitRecord *g_thrownGoodsData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_blitzkrieg_thrown_goods_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_thrownGoodsCollisionShape, sizeof(g_thrownGoodsCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_thrownGoodsData, sizeof(g_thrownGoodsData)},
    {"DAT/ST3CT.BIN", (void *)&g_thrownGoodsCollisionShape, sizeof(g_thrownGoodsCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_thrownGoodsData, sizeof(g_thrownGoodsData)},
    {0},
};
