#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void AbandonedMineEvent52_StartAndLoadSceneData(EventScene *scene);
void RunEventTimelineNoFadeOnSkip(EventScene *scene);
void AbandonedMineEvent52_SaveOpponentAndFinish(EventScene *scene);

/* 0x801018B4 */
EventSceneStepFunc g_abandonedMineEvent52Steps[] = {
    AbandonedMineEvent52_StartAndLoadSceneData,
    RunEventTimelineNoFadeOnSkip,
    AbandonedMineEvent52_SaveOpponentAndFinish,
};

/* 0x801018C0 */
EntitySpawn g_abandonedMineEvent53Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x07, 1, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
