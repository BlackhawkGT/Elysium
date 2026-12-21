#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaEvent5D_StartAndHidePlayer(EventScene *scene);
void SaulKadaEvent5D_RunSkippableTimeline(EventScene *scene);
void SaulKadaEvent5D_SpawnBlitzkriegAndFinish(EventScene *scene);

/* 0x800FE23C in DAT/ST3C01T.BIN */
EventSceneStepFunc g_saulKadaEvent5DSteps[] = {
    SaulKadaEvent5D_StartAndHidePlayer,
    SaulKadaEvent5D_RunSkippableTimeline,
    SaulKadaEvent5D_SpawnBlitzkriegAndFinish,
};
