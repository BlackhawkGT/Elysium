#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent67_StartTimeline(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent67_ChangeAreaAndFinish(EventScene *scene);

/* 0x800EE044 */
EventSceneStepFunc g_sulphurBottomEvent67Steps[] = {
    SulphurBottomEvent67_StartTimeline,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent67_ChangeAreaAndFinish,
};

/* 0x800EDF24 */
EntitySpawn g_sulphurBottomEvent67Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDF38 */
EntitySpawn g_sulphurBottomEvent67Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDF4C */
EntitySpawn g_sulphurBottomEvent67Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};
