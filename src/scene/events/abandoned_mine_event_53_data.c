#include "scene_script.h"
#include "state_tables.h"

/* 0x801018D4 */
SceneWord g_abandonedMineEvent53Commands[11] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(0, 0, -160, 0),
    SCENE_CAMERA_ANGLE(600, 4524, 1548),
    SCENE_END,
};
