#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_abandonedMineEvent52Entity[];

/* 0x80101820 */
SceneWord g_abandonedMineEvent52Commands[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_ON_PLAYER(0, -160, 0),
    SCENE_CAMERA_ANGLE(2672, 272, 900),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 40, 0, -160, 80),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 40, 1104, -32, 292),

    SCENE_AT_CUE(1, 20),
    SCENE_SPAWN(g_abandonedMineEvent52Entity),
    SCENE_END,
};
