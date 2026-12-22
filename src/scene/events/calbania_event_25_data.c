#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* clang-format off */
/* 0x801031C4 */
EntitySpawn g_calbaniaEvent25GlydeDracheAceDescending = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 2, 1, 0, { 0, 0, 0, 0 }, -618, -1152, 1918, 2656
};
/* clang-format on */

void CalbaniaEvent25_PlayVoiceAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);
void CalbaniaEvent25_ChangeAreaAndFinish(EventScene *scene);

/* 0x801033D4 in DAT/ST3001T.BIN */
EventSceneStepFunc g_calbaniaEvent25Steps[] = {
    CalbaniaEvent25_PlayVoiceAndStart,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent25_ChangeAreaAndFinish,
};
