#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x800FAB2C */
EntitySpawn g_sulphurBottomDeckEvent5ASlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3F, 2, 1, 0, { 0, 0, 0, 0 }, 0, -13568, 30720, 0 },
};

/* clang-format off */
/* 0x800FAB40 */
EntitySpawn g_sulphurBottomDeckEvent5ASlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x06, 2, 0, 0, { 0, 0, 0, 0 }, 0, -1728, 7680, 0 },
};
/* clang-format on */

/* 0x800FAB68 */
SceneWord g_sulphurBottomDeckEvent5ACameraScript[58] = {
    SCENE_AT_FRAME(0),
    SCENE_PLACE_PLAYER(0, -512, -2048, 2048),
    SCENE_FOCUS_AT(264, -1780, -1075),
    SCENE_CAMERA_ANGLE(3792, 192, 512),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_sulphurBottomDeckEvent5ASlot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent5ASlot1Spawn),

    SCENE_AT_CUE(1, 60),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 60, 3792, -112, 512),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(272, -2176, -295),
    SCENE_CAMERA_ANGLE(3500, 256, 640),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 60, 272, -2176, -6055),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(26, -938, -1794),
    SCENE_CAMERA_ANGLE(160, 3952, 512),

    SCENE_AT_CUE(4, 0),
    SCENE_REMOVE(g_sulphurBottomDeckEvent5ASlot1Spawn),
    SCENE_FOCUS_AT(-277, -866, -900),
    SCENE_CAMERA_ANGLE(1840, 4032, 512),
    SCENE_END,
};
