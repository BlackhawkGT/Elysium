#include "collision_shape.h"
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_rotating_ice_blades_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_rotatingIceBladesCollisionShapes, sizeof(g_rotatingIceBladesCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_rotatingIceBladesModels, sizeof(g_rotatingIceBladesModels)},
    {"DAT/ST2DT.BIN", (void *)&g_rotatingIceBladesShardModels, sizeof(g_rotatingIceBladesShardModels)},
    {"DAT/ST2DT.BIN", (void *)&g_rotatingIceBladesShardSpots, sizeof(g_rotatingIceBladesShardSpots)},
    {"DAT/ST2ET.BIN", (void *)&g_rotatingIceBladesCollisionShapes, sizeof(g_rotatingIceBladesCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_rotatingIceBladesModels, sizeof(g_rotatingIceBladesModels)},
    {"DAT/ST2ET.BIN", (void *)&g_rotatingIceBladesShardModels, sizeof(g_rotatingIceBladesShardModels)},
    {"DAT/ST2ET.BIN", (void *)&g_rotatingIceBladesShardSpots, sizeof(g_rotatingIceBladesShardSpots)},
    {0},
};
