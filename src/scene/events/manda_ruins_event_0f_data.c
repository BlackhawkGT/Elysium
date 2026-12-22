#include "entity_spawn.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800E723C */
PaddedShortVector g_mandaRuinsEvent0FRingCenter = { 256, -160, 256, 0 };

void MandaRuinsEvent0F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void MandaRuinsEvent0F_ChangeStageAndFinish(EventScene *scene);

/* 0x80108A54 */
EventSceneStepFunc g_mandaRuinsEvent0FSteps[] = {
    MandaRuinsEvent0F_StartAndPlayVoice,
    RunEventTimelineWithActorCues,
    MandaRuinsEvent0F_ChangeStageAndFinish,
};

/* 0x8010888C */
EntitySpawn g_mandaRuinsEvent0FSpawn1[1] = {
    { 0x43, 0, SPAWN_MODEL, 0x08, 0x29, 0, 0, 0, { 0, 0, 0, 0 }, 256, -128, 256, 0 },
};

/* 0x801088A0 */
EntitySpawn g_mandaRuinsEvent0FSpawn2[1] = {
    { 0x43, 1, SPAWN_MODEL, 0x08, 0x29, 0, 1, 0, { 0, 0, 0, 0 }, 1232, -832, 256, 0 },
};

/* 0x801088B4 */
EntitySpawn g_mandaRuinsEvent0FSpawn3[1] = {
    { 0x43, 2, SPAWN_MODEL, 0x08, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, -720, -832, 256, 0 },
};
