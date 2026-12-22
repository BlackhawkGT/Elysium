#include "encounter_geometry.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent47_StartAndSpawnEntities(EventScene *scene);
void RunEventTimelineFastFadeOnSkip_NoCueCheck(EventScene *scene);
void SaulKadaRuinsEvent47_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80108040 */
EventSceneStepFunc g_saulKadaRuinsEvent47Steps[] = {
    SaulKadaRuinsEvent47_StartAndSpawnEntities,
    RunEventTimelineFastFadeOnSkip_NoCueCheck,
    SaulKadaRuinsEvent47_RespawnEntitiesAndFinish,
};

/* 0x80107E78 */
EntitySpawn g_saulKadaRuinsEvent47Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x48, 2, 2, 0, { 0, 0, 0, 0 }, 1024, -832, -3072, 2048 },
};
