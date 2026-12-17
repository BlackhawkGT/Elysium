#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_functions.h"
#include "stage_03_slow_motion_spawns.h"
#include "state_tables.h"

/* 0x800FEC00 */
SwirlPoint g_stage03EventCutsceneBattleEffectSpotsEvery4Frames[4] = {
    { 2240, -864, 768, -64, 0 },
    { 2560, -64, 1024, -64, 0 },
    { 2560, -56, 256, -64, 0 },
    { 2240, -848, 512, -64, 0 },
};

/* clang-format off */
/* 0x800FDBC8 */
Stage03SlowMotionEntities g_stage03SlowMotionEntities = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 180, -256, 1732, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 640, -128, 1712, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, -640, -128, 1712, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -256, 0, 560, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x4E, 0, 0, 0, { 0, 0, 0, 0 }, -248, -200, 696, 2224 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -62, -350, 1550, 3656 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -34, -350, 1518, 3352 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 42, -350, 1542, 2440 },
};
/* clang-format on */
