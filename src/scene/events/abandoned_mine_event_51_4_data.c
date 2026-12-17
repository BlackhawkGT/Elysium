#include "scene_event_steps.h"
#include "state_tables.h"

void AbandonedMineEvent51_StartAndPlacePlayer(EventScene *scene);
void AbandonedMineEvent50_RunTimelineAndTurnHead(EventScene *scene);
void AbandonedMineEvent51_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80101800 */
EventSceneStepFunc g_abandonedMineEvent51Steps[] = {
    AbandonedMineEvent51_StartAndPlacePlayer,
    AbandonedMineEvent50_RunTimelineAndTurnHead,
    AbandonedMineEvent51_RespawnEntitiesAndFinish,
};
