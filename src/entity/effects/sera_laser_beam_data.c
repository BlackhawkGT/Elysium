#include "game_functions.h"
#include "entity_callback_tables.h"
#include "collision_shape.h"

void SeraSparkRing_Init(Model *self);
void SeraSparkRing_AddGlowsOneByOne(Model *self);
void SeraSparkRing_SpiralSpriteSparks(Model *self);
void SeraSparkRing_BurstGlowRing(Model *self);

/* 0x800FB45C */
ModelFunc g_seraSparkRingStates[4] = {
    SeraSparkRing_Init,
    SeraSparkRing_AddGlowsOneByOne,
    SeraSparkRing_SpiralSpriteSparks,
    SeraSparkRing_BurstGlowRing,
};

/* JP 0x800FB46C; US 0x800FB490 in DAT/ST4CT.BIN */
uint8_t g_unusedSeraLaserBeamBytes[16] = { 10, 10, 15, 12, 20, 5, 20, 10, 10, 20, 15, 20, 5, 10, 20, 20 };

/* 0x80101280 */
CollisionShape g_seraLaserBeamCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_sera_laser_beam_data[] = {
    {"DAT/ST4CT.BIN", (void *)&g_seraSparkRingStates, sizeof(g_seraSparkRingStates)},
    {"DAT/ST4CT.BIN", (void *)&g_unusedSeraLaserBeamBytes, sizeof(g_unusedSeraLaserBeamBytes)},
    {"DAT/ST5CT.BIN", (void *)&g_seraLaserBeamCollisionShape, sizeof(g_seraLaserBeamCollisionShape)},
    {0},
};
