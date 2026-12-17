#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomDeckEvent5A_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineDimOnSkip_EndAtPhase1(EventScene *scene);
void SulphurBottomDeckEvent5A_SpawnGeetzAndFinish(EventScene *scene);

/* 0x800FAC80 */
EventSceneStepFunc g_sulphurBottomDeckEvent5ASteps[] = {
    SulphurBottomDeckEvent5A_FixRandomSeedAndStart,
    RunEventTimelineDimOnSkip_EndAtPhase1,
    SulphurBottomDeckEvent5A_SpawnGeetzAndFinish,
};
