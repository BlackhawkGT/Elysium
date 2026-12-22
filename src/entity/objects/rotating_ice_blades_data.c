#include "collision_shape.h"
#include "game_functions.h"
#include "rotating_ice_blade_shards.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FEAE8 in DAT/ST2DT.BIN */
CollisionShape g_rotatingIceBladesCollisionShapes[36] = {
    { -128, 128, -128, 128, -32, 32 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { -64, 64, -64, 64, -32, 32 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { -64, 64, -64, 64, -32, 32 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { -32, 32, -32, 32, -32, 32 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { -32, 32, -32, 32, -32, 32 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { -32, 32, -32, 32, -32, 32 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800FECA0 in DAT/ST2DT.BIN */
RotatingIceBladeShardSpot g_rotatingIceBladesShardSpots[6] = {
    { 0, -48 }, { -48, -104 }, { 48, -104 }, { -96, -160 }, { 0, -160 }, { 96, -160 },
};

/* 0x800FECC8 in DAT/ST2DT.BIN */
uint8_t g_rotatingIceBladesShardModels[8] = {
    3, 4, 5, 3, 4, 5, 3, 4,
};

/* 0x800FEC98 in DAT/ST2DT.BIN */
uint8_t g_rotatingIceBladesModels[8] = { 0, 1, 2, 3, 4, 5, 0, 0 };

void RotatingIceBlades_Init(Model *self);
void RotatingIceBlades_Spin(Model *self);
void RotatingIceBlades_StartRemoval(Model *self);

/* 0x800FECB8 in DAT/ST2DT.BIN */
ModelFunc g_rotatingIceBladesStates[] = {
    RotatingIceBlades_Init,
    RotatingIceBlades_Spin,
    RotatingIceBlades_StartRemoval,
    RemoveModelState,
};
