#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x801057C8 */
EntitySpawn g_mandaRuinsEvent0ABola[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x24, 2, 0, 0, { 0, 0, 0, 0 }, -512, -384, -896, 2048 },
};

void MandaRuinsEvent0A_StartAndSpawnBola(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent0A_SwapModelsAndFinish(EventScene *scene);

/* 0x8010589C */
EventSceneStepFunc g_mandaRuinsEvent0ASteps[] = {
    MandaRuinsEvent0A_StartAndSpawnBola,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent0A_SwapModelsAndFinish,
};
