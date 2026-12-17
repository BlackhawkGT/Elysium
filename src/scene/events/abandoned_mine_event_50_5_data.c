#include "scene_event_steps.h"
#include "state_tables.h"

void AbandonedMineEvent50_StartAndStopPlayer(EventScene *scene);
void AbandonedMineEvent50_RunTimelineAndTurnHead(EventScene *scene);
void AbandonedMineEvent50_ChangeAreaAndFinish(EventScene *scene);

/* 0x801016A4 */
EventSceneStepFunc g_abandonedMineEvent50Steps[] = {
    AbandonedMineEvent50_StartAndStopPlayer,
    AbandonedMineEvent50_RunTimelineAndTurnHead,
    AbandonedMineEvent50_ChangeAreaAndFinish,
};
