#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x801016B0 */
uint32_t g_abandonedMineEvent50CueStart = 0;

void AbandonedMineEvent50_StartAndStopPlayer(EventScene *scene);
void AbandonedMineEvent50_RunTimelineAndTurnHead(EventScene *scene);
void AbandonedMineEvent50_ChangeAreaAndFinish(EventScene *scene);

/* 0x801016A4 */
EventSceneStepFunc g_abandonedMineEvent50Steps[] = {
    AbandonedMineEvent50_StartAndStopPlayer,
    AbandonedMineEvent50_RunTimelineAndTurnHead,
    AbandonedMineEvent50_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_abandoned_mine_event_50_data[] = {
    {"DAT/ST0FT.BIN", &g_abandonedMineEvent50CueStart, sizeof(g_abandonedMineEvent50CueStart)},
    {0},
};
