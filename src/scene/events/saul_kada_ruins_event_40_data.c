#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x801013FC */
EntitySpawn g_saulKadaRuinsEvent40Stalactite[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536, 2048 },
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x51, 2, 0, 0, { 0, 0, 0, 0 }, -1280, -256, 0, 3840 },
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x48, 2, 0, 0, { 0, 0, 0, 0 }, -768, -224, 0, 256 },
};

/* 0x80101438 */
EntitySpawn g_saulKadaRuinsEvent40Entities[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x00, 0x51, 2, 2, 0, { 0, 0, 0, 0 }, -1280, -256, 0, 3840 },
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x00, 0x48, 2, 2, 0, { 0, 0, 0, 0 }, -768, -224, 0, 256 },
};

/* 0x801014B0 */
EntitySpawn g_saulKadaRuinsEvent40PaletteFade[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 12, 0, 0, 0 }, 0, 0, 0, 0 },
};

void SaulKadaRuinsEvent40_StartAndSpawnStalactites(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent40_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x801017AC */
EventSceneStepFunc g_saulKadaRuinsEvent40Steps[] = {
    SaulKadaRuinsEvent40_StartAndSpawnStalactites,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent40_RespawnEntitiesAndFinish,
};
