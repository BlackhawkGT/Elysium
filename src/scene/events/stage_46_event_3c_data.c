#include "game_functions.h"
#include "scene_event_steps.h"
#include "stage_46_event_data.h"
#include "state_tables.h"

/* 0x800F25C0 */
Stage46ExplosionSpot g_stage46Event3CExplosionSpots[4] = {
    { 0, -3584, 0, 1024 },
    { 1024, -3712, 0, 512 },
    { -512, -3520, 0, 768 },
    { 128, -3584, -4096, 768 },
};

void Stage46Event3C_StartAndPlayVoice(EventScene *scene);
void Stage46Event3C_RunTimelineSkipToWhite(EventScene *scene);
void Stage46Event3C_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800F25B4 */
EventSceneStepFunc g_stage46Event3CSteps[] = {
    Stage46Event3C_StartAndPlayVoice,
    Stage46Event3C_RunTimelineSkipToWhite,
    Stage46Event3C_FadeOutAndRestartMainFlow,
};

void Stage46Event3C_ChangeArea(EventScene *scene);
void Stage46Event3C_ExplodeAndFadeToWhite(EventScene *scene);
void StartPlayerStandAnimation(EventScene *scene);

/* 0x800F258C */
EventStep g_stage46Event3CTimeline[5] = {
    EVENT_STEP(0, 0, 111, StartPlayerStandAnimation),
    EVENT_STEP(0, 1, 20, DoNothing),
    EVENT_STEP(0, 2, 20, Stage46Event3C_ChangeArea),
    EVENT_STEP(0, 3, 100, Stage46Event3C_ExplodeAndFadeToWhite),
    EVENT_END,
};
