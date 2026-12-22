#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent66_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent66_ClearSecondKeyAndFinish(EventScene *scene);

/* 0x800EDF18 */
EventSceneStepFunc g_sulphurBottomEvent66Steps[] = {
    SulphurBottomEvent66_StartAndHoldPlayer,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent66_ClearSecondKeyAndFinish,
};

/* 0x800EDDF8 */
EntitySpawn g_sulphurBottomEvent66Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDE0C */
EntitySpawn g_sulphurBottomEvent66Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDE20 */
EntitySpawn g_sulphurBottomEvent66Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};
