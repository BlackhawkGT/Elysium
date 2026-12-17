#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent33_FindZimmermanAndStart(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent33_HurtPlayerAndFinish(EventScene *scene);

/* 0x80106128 */
EventSceneStepFunc g_ninoEvent33Steps[] = {
    NinoEvent33_FindZimmermanAndStart,
    RunEventTimelineDimOnSkip,
    NinoEvent33_HurtPlayerAndFinish,
};
