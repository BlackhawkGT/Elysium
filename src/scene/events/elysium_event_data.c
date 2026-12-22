#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800FE678 */
EntitySpawn g_elysiumEventEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 64 }, -128, -64, 128, 0 },
};

void ElysiumEvent_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void ElysiumEvent_RemoveEntityAndFinish(EventScene *scene);

/* 0x800FE7E8 */
EventSceneStepFunc g_elysiumEventSteps[] = {
    ElysiumEvent_StartAndHoldPlayer,
    RunEventTimelineDimOnSkip,
    ElysiumEvent_RemoveEntityAndFinish,
};
