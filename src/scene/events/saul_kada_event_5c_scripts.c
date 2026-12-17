#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_saulKadaEvent5CSpawn1[];
extern EntitySpawn g_saulKadaEvent5CSpawn2[];

/* 0x800FE0B4 */
SceneWord g_saulKadaEvent5CCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_saulKadaEvent5CSpawn1),
    SCENE_SPAWN(g_saulKadaEvent5CSpawn2),
    SCENE_FOCUS_AT(2110, -530, 2168),
    SCENE_CAMERA_ANGLE(3450, 4050, 534),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 45, 2110, -178, 2168),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(2300, -174, -3204),
    SCENE_CAMERA_ANGLE(-2, -162, 560),

    SCENE_AT_CUE(1, 95),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 79, 2300, -283, -3204),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 79, -2, 278, 560),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(710, -114, -2532),
    SCENE_CAMERA_ANGLE(998, 34, 560),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_ON_ENTITY(0, -302, -198, 8),
    SCENE_CAMERA_ANGLE(3094, 63, 564),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(-1864, -174, -1790),
    SCENE_CAMERA_ANGLE(1776, 3908, 564),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-1539, -178, -136),
    SCENE_CAMERA_ANGLE(3872, -112, 564),
    SCENE_END,
};
