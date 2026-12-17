#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomDeckEvent5B_FixRandomSeedAndStart(EventScene *scene);
void SulphurBottomDeckEvent5B_RunSkippableTimeline(EventScene *scene);
void SulphurBottomDeckEvent5B_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x800FADCC */
EventSceneStepFunc g_sulphurBottomDeckEvent5BSteps[] = {
    SulphurBottomDeckEvent5B_FixRandomSeedAndStart,
    SulphurBottomDeckEvent5B_RunSkippableTimeline,
    SulphurBottomDeckEvent5B_RestoreRandomSeedAndFinish,
};
