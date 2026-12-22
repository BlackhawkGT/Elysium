#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent23_FadeInAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void CalbaniaEvent23_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA850 */
EventSceneStepFunc g_calbaniaEvent23Steps[] = {
    CalbaniaEvent23_FadeInAndPlayVoice,
    RunEventTimelineDimOnSkip_NoCueCheck,
    CalbaniaEvent23_PlacePlayerAndFinish,
};

/* clang-format off */
/* 0x800FA770 */
EntitySpawn g_calbaniaEvent23Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, 236, 0, 70, 248 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA784 */
EntitySpawn g_calbaniaEvent23Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 1, 0, { 0, 0, 0, 0 }, -424, 0, 436, 2880 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA798 */
EntitySpawn g_calbaniaEvent23Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x2D, 2, 2, 0, { 0, 0, 0, 0 }, -35, 0, -85, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA7AC */
EntitySpawn g_calbaniaEvent23Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x71, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */
