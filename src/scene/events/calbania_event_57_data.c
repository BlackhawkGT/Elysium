#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent57_StartEntityDescent(EventScene *scene);
void CalbaniaEvent57_LowerEntityToLanding(EventScene *scene);
void CalbaniaEvent57_RemoveEntityAndFinish(EventScene *scene);

/* 0x800F1DBC */
EventSceneStepFunc g_calbaniaEvent57Steps[] = {
    CalbaniaEvent57_StartEntityDescent,
    CalbaniaEvent57_LowerEntityToLanding,
    CalbaniaEvent57_RemoveEntityAndFinish,
};
