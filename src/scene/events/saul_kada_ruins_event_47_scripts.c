#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_saulKadaRuinsEvent47Slot0Spawn[];

/* 0x80107F04 */
SceneWord g_saulKadaRuinsEvent47CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(1020, -547, -2334),
    SCENE_CAMERA_ANGLE(2048, 3872, 672),
    SCENE_SPAWN(g_saulKadaRuinsEvent47Slot0Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(1546, -1232, -2743),
    SCENE_CAMERA_ANGLE(1824, 3808, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(1020, -835, -3310),
    SCENE_CAMERA_ANGLE(2048, 4064, 672),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(2315, -80, -2025),
    SCENE_CAMERA_ANGLE(2176, 4080, 704),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(1020, -547, -2334),
    SCENE_CAMERA_ANGLE(2048, 3872, 672),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(752, -240, -1477),
    SCENE_CAMERA_ANGLE(1872, 3984, 704),
    SCENE_END,
};
