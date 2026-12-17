#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent40_StartAndSpawnStalactites(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent40_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x801017AC */
EventSceneStepFunc g_saulKadaRuinsEvent40Steps[] = {
    SaulKadaRuinsEvent40_StartAndSpawnStalactites,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent40_RespawnEntitiesAndFinish,
};
