#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* clang-format off */
/* 0x8010151C */
EntitySpawn g_motherZoneEvent6DSera[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x02, 0x83, 3, 0, 0, { 0, 0, 0, 0 }, 128, -848, -1408, 2048 },
};
/* clang-format on */

void MotherZoneEvent6D_LoadVoiceAndStart(EventScene *scene);
void MotherZoneEvent6D_RunTimelineSkipToWhite(EventScene *scene);
void MotherZoneEvent6D_ChangeToStaffRollAndFinish(EventScene *scene);

/* 0x80101A58 */
EventSceneStepFunc g_motherZoneEvent6DSteps[] = {
    MotherZoneEvent6D_LoadVoiceAndStart,
    MotherZoneEvent6D_RunTimelineSkipToWhite,
    MotherZoneEvent6D_ChangeToStaffRollAndFinish,
};

/* 0x80101530 */
EntitySpawn g_motherZoneEvent6DSpawn1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, 40, 0, 277, 0 },
};

/* 0x80101544 */
EntitySpawn g_motherZoneEvent6DSpawn2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x68, 0, 0, 0, { 0, 0, 0, 0 }, 40, 0, 277, 0 },
};
