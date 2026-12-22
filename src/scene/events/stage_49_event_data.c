#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void Stage49Event_SaveReturnSpotAndStart(EventScene *scene);
void Stage49Event_RunSkippableTimelineAndFace(EventScene *scene);
void Stage49Event_ReturnPlayerAndFinish(EventScene *scene);

/* 0x800EC97C */
EventSceneStepFunc g_stage49EventSteps[] = {
    Stage49Event_SaveReturnSpotAndStart,
    Stage49Event_RunSkippableTimelineAndFace,
    Stage49Event_ReturnPlayerAndFinish,
};

/* 0x800EC4EC */
EntitySpawn g_stage49EventFlutter[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 1, 0, { 0, 0, 0, 0 }, 1536, 1152, 4352, 1920 },
};

/* 0x800EC528 */
EntitySpawn g_stage49EventStormBackdrop[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, 0x08, 0x12, 0, 3, 0, { 0, 0, 0, 5 }, 0, 0, 5000, 0 },
};

/* 0x800EC53C */
EntitySpawn g_stage49EventStormRings[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_MODEL, 0x0C, 0x12, 0, 2, 0, { 0, 0, 0, 3 }, -368, 3904, 8288, 0 },
};

/* 0x800EC578 */
EntitySpawn g_stage49EventCue1Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 0, 0, 0, 0 }, 0, 152, 176, 1024 },
};

/* 0x800EC58C */
EntitySpawn g_stage49EventCue3Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 1, 0, 0, 0 }, 0, 176, 24, 0 },
};

/* 0x800EC5A0 */
EntitySpawn g_stage49EventCue4Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 2, 0, 0, 0 }, -368, 448, 8288, 0 },
};

/* 0x800EC5B4 */
EntitySpawn g_stage49EventCue6Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 3, 0, 0, 0 }, 2304, -992, -13568, 2048 },
};
