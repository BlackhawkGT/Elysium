#include "collision_shape.h"
#include "hit_record.h"
#include "object_functions.h"
#include "state_tables.h"

/* 0x80101428 */
CollisionShape g_thrownGoodsCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x80101808 */
HitRecord *g_thrownGoodsData = 0;

void BlitzkriegThrownGoods_Init(Model *self);
void BlitzkriegThrownGoods_PuffAndRemove(Model *self);
void BlitzkriegThrownGoods_StartWithRandomAngle(Model *self);
void BlitzkriegThrownGoods_SpinAndDrawRing(Model *self);
void BlitzkriegThrownGoods_RingPuffAndRemove(Model *self);

/* 0x80101408 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegThrownGoodsTumbleStates[] = {
    BlitzkriegThrownGoods_Init,
    BlitzkriegThrownGoods_TumbleAndBounce,
    BlitzkriegThrownGoods_PuffAndRemove,
};

/* 0x80101414 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegThrownGoodsSpinningRingStates[] = {
    BlitzkriegThrownGoods_StartWithRandomAngle,
    BlitzkriegThrownGoods_SpinAndDrawRing,
    BlitzkriegThrownGoods_RingPuffAndRemove,
};

/* 0x80101420 in DAT/ST3C01T.BIN */
ModelFunc *g_blitzkriegThrownGoodsStates[] = {
    g_blitzkriegThrownGoodsTumbleStates,
    g_blitzkriegThrownGoodsSpinningRingStates,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_blitzkrieg_thrown_goods_data[] = {
    {"DAT/ST3C01T.BIN", &g_thrownGoodsData, sizeof(g_thrownGoodsData)},
    {"DAT/ST3CT.BIN", &g_thrownGoodsData, sizeof(g_thrownGoodsData)},
    {0},
};
