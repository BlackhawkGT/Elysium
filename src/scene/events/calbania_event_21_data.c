#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x80102CA4 */
EntitySpawn g_calbaniaEvent21Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, -2643, -832, -344, 2048 },
};

void CalbaniaEvent21_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);
void CalbaniaEvent21_ChangeStageAndFinish(EventScene *scene);

/* 0x80102DEC in DAT/ST3001T.BIN */
EventSceneStepFunc g_calbaniaEvent21Steps[] = {
    CalbaniaEvent21_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent21_ChangeStageAndFinish,
};
