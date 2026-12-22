#include "game_globals.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void Stage53Event61_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage53Event61_ChangeStageAndFinish(EventScene *scene);

/* 0x800EF2B0 in DAT/ST5301T.BIN */
EventSceneStepFunc g_stage53Event61Steps[] = {
    Stage53Event61_StartAndPlayVoice,
    RunEventTimelineWithActorCues,
    Stage53Event61_ChangeStageAndFinish,
};

/* 0x800EF140 */
EntitySpawn g_stage53Event61Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x09, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, 87, 0 },
};

/* 0x800EF154 */
EntitySpawn g_stage53Event61Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x72, 1, 0, 0, { 0, 0, 0, 0 }, -56, 0, 149, 0 },
};

/* 0x800EF168 */
EntitySpawn g_stage53Event61Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x69, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, 212, 0 },
};

/* 0x800EF17C */
EntitySpawn g_stage53Event61Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x2D, 0, 0, 0, { 0, 0, 0, 0 }, -102, 0, -102, 0 },
};
