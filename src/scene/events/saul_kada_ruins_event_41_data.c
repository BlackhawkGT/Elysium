#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "position_spot.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x801017B8 */
EntitySpawn g_saulKadaRuinsEvent41Stalactite[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536, 2048 },
    { ENTITY_ACTIVE, 1, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 12, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x51, 2, 1, 0, { 0, 0, 0, 0 }, -768, -256, 256, 256 },
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x48, 2, 1, 0, { 0, 0, 0, 0 }, -1280, -224, 256, 3840 },
};

/* clang-format off */
/* 0x80101830 */
EntitySpawn g_saulKadaRuinsEvent41Entities[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_B_TEMPERATURE_DROPPING, 0, 13, 0 }, 0, 0, 0, 0x589 },
    { ENTITY_ACTIVE, 1, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* 0x80101858 */
EntitySpawn g_saulKadaRuinsEvent41PaletteFades[3] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 14, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 15, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 16, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x80101AA4 */
PositionSpot g_saulKadaRuinsEvent41RisingSmokeSpots[3] = {
    { -768, 48, -1152, 0 },
    { -1008, 32, -1136, 0 },
    { -1376, 64, -1248, 0 },
};

void SaulKadaRuinsEvent41_StartAndSpawnStalactites(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent41_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80101ABC */
EventSceneStepFunc g_saulKadaRuinsEvent41Steps[] = {
    SaulKadaRuinsEvent41_StartAndSpawnStalactites,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent41_RespawnEntitiesAndFinish,
};
