#include "calinca_ruins_scene_tables.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x80104048 */
CalincaRuinsEvent49Entities g_calincaRuinsEvent49Entities = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4A, 1, 0, 0, { 0, 0, 0, 0 }, -4096, -461, 5232, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x4A, 1, 0, 0, { 0, 0, 0, 0 }, -4096, -461, 5376, 768 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x4A, 1, 0, 0, { 0, 0, 0, 0 }, -4096, -461, 4992, 1536 }
};

void CalincaRuinsEvent49_StartAndSpawnHangekals(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void CalincaRuinsEvent49_FinishAndChangeArea(EventScene *scene);

/* 0x80104120 */
EventSceneStepFunc g_calincaRuinsEvent49Steps[] = {
    CalincaRuinsEvent49_StartAndSpawnHangekals,
    RunEventTimelineDimOnSkip_NoCueCheck,
    CalincaRuinsEvent49_FinishAndChangeArea,
};
