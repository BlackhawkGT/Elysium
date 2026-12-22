#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800F6B5C */
EntitySpawn g_saulKadaRuinsEvent2DScreenWave[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
};

void SaulKadaRuinsEvent2D_StartAndPlayVoice(EventScene *scene);
void SaulKadaRuinsEvent2D_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x800F6D80 in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsEvent2DSteps[] = {
    SaulKadaRuinsEvent2D_StartAndPlayVoice,
    SaulKadaRuinsEvent2D_RunSkippableTimeline,
    SaulKadaRuinsEvent2D_RespawnEntitiesAndFinish,
};

/* 0x800F6B48 */
EntitySpawn g_saulKadaRuinsEvent2DWojigairon[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x45, 1, 0, 0, { 0, 0, 0, 0 }, 512, 0, 512, 1024 },
};
