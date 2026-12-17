#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_sulphurBottomDeckEvent5BSpawn1[];
extern EntitySpawn g_sulphurBottomDeckEvent5BSpawn2[];

/* 0x800FACB4 */
SceneWord g_sulphurBottomDeckEvent5BCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_PLACE_PLAYER(0, -512, -2048, 2048),
    SCENE_SPAWN(g_sulphurBottomDeckEvent5BSpawn1),
    SCENE_SPAWN(g_sulphurBottomDeckEvent5BSpawn2),
    SCENE_FOCUS_AT(0, -964, -2304),
    SCENE_CAMERA_ANGLE(0, 0, 512),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 180, 0, -964, -772),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(823, -1044, -709),
    SCENE_CAMERA_ANGLE(3520, 0, 512),

    SCENE_AT_CUE(2, 150),
    SCENE_FOCUS_AT(-68, -788, -2161),
    SCENE_CAMERA_ANGLE(2256, 128, 512),

    SCENE_AT_CUE(2, 180),
    SCENE_FOCUS_AT(-169, -951, -1566),
    SCENE_CAMERA_ANGLE(102, 96, 512),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-5493, 1512, -9119),
    SCENE_CAMERA_ANGLE(448, 176, 512),
    SCENE_END,
};
