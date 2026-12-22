#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent39_ChangeAreaAndStart(EventScene *scene);
void NinoEvent39_RunSkippableTimeline(EventScene *scene);
void NinoEvent39_ChangeAreaAndFinish(EventScene *scene);

/* 0x801080EC in DAT/ST1703T.BIN */
EventSceneStepFunc g_ninoEvent39Steps[] = {
    NinoEvent39_ChangeAreaAndStart,
    NinoEvent39_RunSkippableTimeline,
    NinoEvent39_ChangeAreaAndFinish,
};

/* clang-format off */
/* 0x80107D60 */
EntitySpawn g_ninoEvent39Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x54, 0, 0, 0, { 0, 0, 0, 0 }, 0, -2048, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D74 */
EntitySpawn g_ninoEvent39GlydesAirship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x54, 0, 1, 0, { 0, 0, 0, 0 }, 0, -2048, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D88 */
EntitySpawn g_ninoEvent39GlydeTalking[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x69, 0, 0, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D9C */
EntitySpawn g_ninoEvent39GlydeStanding[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x69, 0, 1, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DB0 */
EntitySpawn g_ninoEvent39Variant3Birdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, 96, 0, -96, 1664 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DC4 */
EntitySpawn g_ninoEvent39BlinkingBirdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 2, 4, 0, { 0, 0, 0, 0 }, 0, 0, -96, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DD8 */
EntitySpawn g_ninoEvent39Variant2Birdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x2D, 2, 2, 0, { 0, 0, 0, 0 }, -96, 0, -96, 2304 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DEC */
EntitySpawn g_ninoEvent39Variant1Birdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 2, 1, 0, { 0, 0, 0, 0 }, 0, 48, -256, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E00 */
EntitySpawn g_ninoEvent39LoopingAnimatedModel[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x02, 0x6A, 0, 0, 0, { 1, 0, 0, 0 }, 0, 48, -256, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E14 */
EntitySpawn g_ninoEvent39Variant0Birdbot1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, 128, 32, 80, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E28 */
EntitySpawn g_ninoEvent39Variant0Birdbot2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, -128, 32, 80, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E3C */
EntitySpawn g_ninoEvent39Birdbots[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, -128, 96, -224, 256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 },    0,  0,    0,   0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E64 */
EntitySpawn g_ninoEvent39Johnny[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_ACTOR, 0x02, 0x5C, 0, 1, 0, { 0, 0, 0, 0 }, -2816, -2049, -1920, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E78 */
EntitySpawn g_ninoEvent39Guildmaster[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_ACTOR, 0x02, 0x5B, 0, 1, 0, { 0, 0, 0, 0 }, -2834, -2049, -1983, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E8C */
EntitySpawn g_ninoEvent39Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_ACTOR, 0x02, 0x02, 0,  1, 0, { 0, 0, 0, 0 },    -2816, -2049, -1850,  1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_ACTOR, 0x02, 0x00, 0, 29, 0, { 0, 129, 1, MESSAGE_NINO_SHIP_DOCK_DONE_FOR_WORKER_TALK }, -2816, -2048,  -896, 63744 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 18, SPAWN_ACTOR, 0x02, 0x00, 0, 30, 0, { 1, 129, 0, MESSAGE_NINO_SHIP_DOCK_WORRIED_WORKER_TALK }, -2816, -2048,  -640, 65216 },
};
/* clang-format on */
