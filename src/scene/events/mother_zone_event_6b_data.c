#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* clang-format off */
/* 0x800FB888 */
EntitySpawn g_motherZoneEvent6BSera[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x02, 0x7D, 0, 0, 0, { 0, 0, 0, 0 }, 0, -32, -512, 0 },
};
/* clang-format on */

void MotherZoneEvent6B_LoadVoiceAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void MotherZoneEvent6B_SpawnSeraAndFinish(EventScene *scene);

/* 0x800FBB14 */
EventSceneStepFunc g_motherZoneEvent6BSteps[] = {
    MotherZoneEvent6B_LoadVoiceAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    MotherZoneEvent6B_SpawnSeraAndFinish,
};
