#include "calinca_ruins_stage.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaRuinsEvent48_HidePlayerAndSetTransition(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void CalincaRuinsEvent48_ChangeAreaAndFinish(EventScene *scene);

/* 0x800FF18C */
EventSceneStepFunc g_calincaRuinsEvent48Steps[] = {
    CalincaRuinsEvent48_HidePlayerAndSetTransition,
    RunEventTimelineDimOnSkip_NoCueCheck,
    CalincaRuinsEvent48_ChangeAreaAndFinish,
};

/* 0x800FF0E4 */
EntitySpawn g_calincaRuinsEvent48Area7Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 1, 0, { 0, 0, 0, 0 }, 0, -512, 0, 0 },
};

/* 0x800FF0F8 */
EntitySpawn g_calincaRuinsEvent48Area9Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 1, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
};
