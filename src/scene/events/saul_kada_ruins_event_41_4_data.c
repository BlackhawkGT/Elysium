#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent41_StartAndSpawnStalactites(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent41_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80101ABC */
EventSceneStepFunc g_saulKadaRuinsEvent41Steps[] = {
    SaulKadaRuinsEvent41_StartAndSpawnStalactites,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent41_RespawnEntitiesAndFinish,
};
