#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800F9B4C */
EntitySpawn g_stage52EventPlayerGlows[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_UNIT, 0x0E, 0x21, 0, 0, 0, { 0, 16, 16, 16 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_UNIT, 0x0E, 0x21, 0, 0, 0, { 0, 240, 16, 1 }, 0, 0, 0, 0 },
};

/* 0x800F9B9C */
EntitySpawn g_stage52EventScreenWave[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 18, SPAWN_UNIT, 0x0A, 0x0A, 0, 6, 0, { 128, 128, 128, 0 }, 0, 0, 0, 0 },
};

/* 0x800F9AC0 */
EntitySpawn g_stage52EventPulsingGlowDisk[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_UNIT, 0x0E, 0x21, 0, 7, 0, { 32, 24, 0, 0 }, 128, -144, 46, 0 },
};

/* 0x800F9AD4 */
EntitySpawn g_stage52EventTrailingRibbon[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_UNIT, 0x0A, 0x21, 0, 4, 0, { 0, 0, 0, 64 }, 128, -144, 46, 0 },
};

/* 0x800F9B88 */
EntitySpawn g_stage52EventGlowOnEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_UNIT, 0x0E, 0x21, 0, 1, 0, { 0, 18, 8, 1 }, 0, 0, 0, 0 },
};

void Stage52Event_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void Stage52Event_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x800FA220 */
EventSceneStepFunc g_stage52EventSteps[] = {
    Stage52Event_FixRandomSeedAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    Stage52Event_RestoreRandomSeedAndFinish,
};

/* clang-format off */
/* 0x800F9AAC */
EntitySpawn g_stage52EventSlot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 6, SPAWN_ACTOR, 0x00, 0x4C, 0, 2, 0, { 0, 0, 0, 0 }, 128, 0, 46, 2048 },
};
/* clang-format on */
