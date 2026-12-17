#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x801084F4 */
EntitySpawn g_mandaRuinsEvent0BSlot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x24, 1, 0, 0, { 0, 0, 0, 0 }, 0, -256, 0, 2048 },
};

/* 0x80108508 */
EntitySpawn g_mandaRuinsEvent0BSlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x15, 1, 0, 0, { 0, 0, 0, 0 }, 0, -193, -512, 2048 },
};

/* clang-format off */
/* 0x8010851C */
EntitySpawn g_mandaRuinsEvent0BSlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 2, 0, 0, { 0, 0, 0, 0 }, 768, -1024, -1536, 0 },
};

/* 0x80108530 */
EntitySpawn g_mandaRuinsEvent0BSlot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 2, 0, 0, { 1, 0, 0, 0 }, -768, -1024, -1536, 0 },
};

/* 0x80108544 */
EntitySpawn g_mandaRuinsEvent0BSlot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 2, 0, 0, { 2, 0, 0, 0 }, -768, -1024, 512, 0 },
};

/* 0x80108558 */
EntitySpawn g_mandaRuinsEvent0BSlot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 2, 0, 0, { 3, 0, 0, 0 }, 768, -1024, 512, 0 },
};

/* 0x8010856C */
EntitySpawn g_mandaRuinsEvent0BSlot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x17, 2, 1, 0, { 0, 0, 0, 0 }, 0, -1024, -512, 0 },
};
/* clang-format on */

/* 0x8010860C */
SceneWord g_mandaRuinsEvent0BCameraScript[79] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_PLAYER(-662, 336, 906),
    SCENE_CAMERA_ANGLE(3684, 262, 1424),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(358, 64, -918),
    SCENE_CAMERA_ANGLE(1634, 332, 1456),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot1Spawn),

    SCENE_AT_CUE(1, 45),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot2Spawn),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot3Spawn),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot4Spawn),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot5Spawn),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot6Spawn),

    SCENE_AT_CUE(1, 65),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 15, 190, -186, -582),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 15, 1634, 332, 1456),

    SCENE_AT_CUE(1, 125),
    SCENE_SPAWN(g_mandaRuinsEvent0BSlot0Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_ON_PLAYER(-300, 98, 400),
    SCENE_CAMERA_ANGLE(3888, 90, 1424),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, -300, -82, 400),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 3888, 90, 1424),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-20, -628, -942),
    SCENE_CAMERA_ANGLE(2064, 3962, 1280),
    SCENE_END,
};
