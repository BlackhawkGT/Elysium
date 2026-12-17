#include "scene_event_steps.h"
#include "state_tables.h"

void AbandonedMineEvent54_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void AbandonedMineEvent54_LockDoorsAndFinish(EventScene *scene);

/* 0x80101A6C */
EventSceneStepFunc g_abandonedMineEvent54Steps[] = {
    AbandonedMineEvent54_StartAndPlacePlayer,
    RunEventTimelineDimOnSkip,
    AbandonedMineEvent54_LockDoorsAndFinish,
};
