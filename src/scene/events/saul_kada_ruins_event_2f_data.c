#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800F6D8C */
EntitySpawn g_saulKadaRuinsEvent2FWojigairon[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x45, 2, 0, 0, { 0, 0, 0, 0 }, 256, 0, -768, 1024 },
};

void SaulKadaRuinsEvent2F_SpawnWojigaironAndStart(EventScene *scene);
void SaulKadaRuinsEvent2F_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent2F_LoadEntitiesAndFinish(EventScene *scene);

/* 0x800F6F50 in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsEvent2FSteps[] = {
    SaulKadaRuinsEvent2F_SpawnWojigaironAndStart,
    SaulKadaRuinsEvent2F_RunSkippableTimeline,
    SaulKadaRuinsEvent2F_LoadEntitiesAndFinish,
};
