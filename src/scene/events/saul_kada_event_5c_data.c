#include "entity_spawn.h"
#include "player.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FDFFC */
EntitySpawn g_saulKadaEvent5CLeopordo1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x0D, 1, 0, 0, { 0, 0, 0, 0 }, -1792, 0, 3904, 0 },
};

/* 0x800FE010 */
EntitySpawn g_saulKadaEvent5CLeopordo2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x0D, 1, 0, 0, { 0, 0, 0, 0 }, -1344, 0, 3584, 0 },
};

/* 0x800FE024 */
EntitySpawn g_saulKadaEvent5CLeopordo3[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x0D, 1, 0, 0, { 0, 0, 0, 0 }, -2240, 0, 3584, 0 },
};

/* 0x800FE038 */
EntitySpawn g_saulKadaEvent5CSpawner[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_SMALL, SPAWN_LATE_UPDATE | 0x02, 0x0A, 0, 1, 0, { 2, 0, 0, 0 }, -2304, 0, 768, 0 },
};

/* 0x800FE04C */
EntitySpawn g_saulKadaEvent5CSpawners[2] = {
    { ENTITY_ACTIVE, 6, SPAWN_SMALL, SPAWN_LATE_UPDATE | 0x02, 0x0A, 0, 1, 0, { 2, 0, 0, 0 }, -2304, 0, 2304, 0 },
    { ENTITY_ACTIVE, 7, SPAWN_SMALL, SPAWN_LATE_UPDATE | 0x02, 0x0A, 0, 1, 0, { 2, 0, 0, 0 }, -1280, 0, 2304, 0 },
};

/* 0x800FE074 */
PositionSpot g_saulKadaEvent5CFallingDebrisSpots[8] = {
    { -1920, -96, -2048, 0 }, { -1664, -96, -2048, 0 }, { -1792, -384, 1536, 0 }, { -2304, -384, 1536, 0 },
    { -1536, -384, 1536, 0 }, { -1792, -128, 1536, 0 }, { -2304, -128, 1536, 0 }, { -1536, -128, 1536, 0 },
};

/* 0x800FE218 */
int16_t g_saulKadaFallingDebrisSettings[8][6] = {
    { 2048, -32, -64, -256, -256, 512 }, { 2048, -128, -128, -128, -512, 512 }, { 2048, 32, -48, 32, -640, 256 },
    { 2048, 16, 32, -384, -384, 64 },    { 2048, 32, 16, 448, -512, 128 },      { 2048, 32, 64, 32, -384, 384 },
    { 2048, 16, 128, -384, -256, 96 },   { 2048, 32, -96, 448, -256, 192 },
};
