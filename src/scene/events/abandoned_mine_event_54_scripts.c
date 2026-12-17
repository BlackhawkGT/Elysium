#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_abandonedMineEvent54Slot0Spawn[];
extern EntitySpawn g_abandonedMineEvent54Slot1Spawn[];
extern EntitySpawn g_abandonedMineEvent54Entities[];

/* 0x80101988 */
SceneWord g_abandonedMineEvent54Commands[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-283, -510, 303),
    SCENE_CAMERA_ANGLE(1245, 250, 256),
    SCENE_SPAWN(g_abandonedMineEvent54Slot0Spawn),
    SCENE_SPAWN(g_abandonedMineEvent54Slot1Spawn),
    SCENE_SPAWN(g_abandonedMineEvent54Entities),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_CUE(2, 0),

    SCENE_AT_CUE(2, 41),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 25, -283, -510, 303),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 25, -127, 263, 256),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-982, -101, 1490),
    SCENE_CAMERA_ANGLE(3325, 72, 708),
    SCENE_END,
};
