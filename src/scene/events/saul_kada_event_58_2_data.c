#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaEvent58_StartLanding(EventScene *scene);
void SaulKadaEvent58_LowerEntityToLanding(EventScene *scene);
void SaulKadaEvent58_RemoveEntityAndFinish(EventScene *scene);

/* 0x800FB8EC */
EventSceneStepFunc g_saulKadaEvent58Steps[] = {
    SaulKadaEvent58_StartLanding,
    SaulKadaEvent58_LowerEntityToLanding,
    SaulKadaEvent58_RemoveEntityAndFinish,
};
