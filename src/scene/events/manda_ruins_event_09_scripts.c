#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x80105620 */
EntitySpawn g_mandaRuinsEvent09Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x24, 1, 0, 0, { 0, 0, 0, 0 }, -512, -640, -896, 2048 },
};

/* 0x8010565C */
SceneWord g_mandaRuinsEvent09CameraScript[74] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(40, -100, -50),
    SCENE_CAMERA_ANGLE(3550, 400, 850),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_mandaRuinsEvent09Slot0Spawn),
    SCENE_FOCUS_AT(-578, -270, -630),
    SCENE_CAMERA_ANGLE(2166, 4076, 776),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 45, -578, -606, -630),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 45, 2166, 3808, 776),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_ON_PLAYER(-48, -36, 190),
    SCENE_CAMERA_ANGLE(4000, 228, 460),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-578, -606, -630),
    SCENE_CAMERA_ANGLE(2166, 3808, 776),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_ON_PLAYER(-74, -52, 102),
    SCENE_CAMERA_ANGLE(3878, 196, 840),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-864, -452, -977),
    SCENE_CAMERA_ANGLE(2406, 4084, 840),
    SCENE_END,
};
