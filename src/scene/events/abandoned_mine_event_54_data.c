#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* clang-format off */
/* 0x8010194C */
EntitySpawn g_abandonedMineEvent54Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x6F, 0, 0, 0, { 1, 32, 16, MESSAGE_ABANDONED_MINE_BIG_REFRACTOR_BEHIND_BARRIER }, 0, -288, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x55, 1, 0, 0, { 0, 0, 0, MESSAGE_ABANDONED_MINE_BLEEDING_BADLY }, -560, -1, 1376, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x60, 1, 0, 0, { 0, 0, 0, MESSAGE_ABANDONED_MINE_HOW_WAS_IT }, -608, -1, 1336, 3384 },
};
/* clang-format on */

void AbandonedMineEvent54_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void AbandonedMineEvent54_LockDoorsAndFinish(EventScene *scene);

/* 0x80101A6C */
EventSceneStepFunc g_abandonedMineEvent54Steps[] = {
    AbandonedMineEvent54_StartAndPlacePlayer,
    RunEventTimelineDimOnSkip,
    AbandonedMineEvent54_LockDoorsAndFinish,
};
