#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void MotherZoneEvent75_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void MotherZoneEvent75_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x80101BB4 */
EventSceneStepFunc g_motherZoneEvent75Steps[] = {
    MotherZoneEvent75_FixRandomSeedAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    MotherZoneEvent75_RestoreRandomSeedAndFinish,
};

/* clang-format off */
/* 0x80101A64 */
EntitySpawn g_motherZoneEvent75Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 1, SPAWN_ACTOR, 0x00, 0x83, 1, 0, 0, { 0, 0, 0, 0 }, 0, -1152, -1488, 2048 },
};
/* clang-format on */
