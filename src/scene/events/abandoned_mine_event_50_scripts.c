#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_abandonedMineEvent50Entities[];

/* 0x801015F0 */
SceneWord g_abandonedMineEvent50Commands[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_abandonedMineEvent50Entities),
    SCENE_FOCUS_AT(4540, -164, 119),
    SCENE_CAMERA_ANGLE(1278, 97, -2),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(4324, -667, -428),
    SCENE_CAMERA_ANGLE(680, 428, -19),
    SCENE_END,
};
