#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x8010877C */
EntitySpawn g_mandaRuinsEvent0CBola[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x24, 1, 1, 0, { 0, 0, 0, 0 }, 0, -224, -128, 2048 },
};

void MandaRuinsEvent0C_SpawnBolaAndStart(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent0C_SwapModelsAndFinish(EventScene *scene);

/* 0x80108880 */
EventSceneStepFunc g_mandaRuinsEvent0CSteps[] = {
    MandaRuinsEvent0C_SpawnBolaAndStart,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent0C_SwapModelsAndFinish,
};
