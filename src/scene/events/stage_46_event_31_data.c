#include "game_functions.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "scene_event_steps.h"

void Stage46Event31_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void Stage46Event31_ChangeStageAndFinish(EventScene *scene);

/* 0x800F2458 */
EventSceneStepFunc g_stage46Event31Steps[3] = {
    Stage46Event31_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    Stage46Event31_ChangeStageAndFinish,
};

/* 0x800F2464 */
int16_t g_unusedStage46Event31Halfwords[4] = { -224, -128, -240, 0 };

/* 0x800F246C */
int16_t g_stage46Event31NinoDefenseGunShellSpot1[4] = { 1024, -3456, -384, 0 };

/* 0x800F2474 */
int16_t g_stage46Event31NinoDefenseGunShellSpot2[8] = {
    -256, -3456, -896, 0, -208, -2064, 0, 0,
};
