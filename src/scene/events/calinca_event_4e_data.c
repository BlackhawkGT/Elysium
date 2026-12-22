#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800F255C */
EntitySpawn g_calincaEvent4EEntity = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 2, 16, 0, { 0, 0, 0, 0 }, -848, -190, -6672, 0
};

void CalincaEvent4E_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);
void CalincaEvent4E_RemoveEntityAndFinish(EventScene *scene);

/* 0x800F2614 */
EventSceneStepFunc g_calincaEvent4ESteps[] = {
    CalincaEvent4E_StartAndHoldPlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent4E_RemoveEntityAndFinish,
};
