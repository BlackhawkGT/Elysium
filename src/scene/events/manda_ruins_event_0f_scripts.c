#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_mandaRuinsEvent0FSpawn1[];
extern EntitySpawn g_mandaRuinsEvent0FSpawn2[];
extern EntitySpawn g_mandaRuinsEvent0FSpawn3[];

/* 0x801088C8 */
SceneWord g_mandaRuinsEvent0FCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-195, -535, -1742),
    SCENE_CAMERA_ANGLE(1549, 347, 0),

    SCENE_AT_CUE(0, 80),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 70, -554, -963, -1412),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(859, -312, -515),
    SCENE_CAMERA_ANGLE(3678, 127, 0),
    SCENE_SPAWN(g_mandaRuinsEvent0FSpawn1),
    SCENE_SPAWN(g_mandaRuinsEvent0FSpawn2),
    SCENE_SPAWN(g_mandaRuinsEvent0FSpawn3),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(225, -1363, -290),
    SCENE_CAMERA_ANGLE(326, 728, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-395, 123, -663),
    SCENE_CAMERA_ANGLE(486, 3694, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(256, -2160, -2129),
    SCENE_CAMERA_ANGLE(0, 400, 0),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-267, -489, -2410),
    SCENE_CAMERA_ANGLE(199, 9, 0),

    SCENE_AT_CUE(5, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 80, -194, -246, -2211),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 80, 199, -387, 0),
    SCENE_END,
};
