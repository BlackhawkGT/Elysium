#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent46_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SaulKadaRuinsEvent46_SpawnKeyAndFinish(EventScene *scene);

/* 0x80107E6C */
EventSceneStepFunc g_saulKadaRuinsEvent46Steps[] = {
    SaulKadaRuinsEvent46_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    SaulKadaRuinsEvent46_SpawnKeyAndFinish,
};
