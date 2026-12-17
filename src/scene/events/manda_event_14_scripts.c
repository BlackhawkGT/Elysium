#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns. */
/* 0x800F4770 */
EntitySpawn g_mandaEvent14Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x3A, 0, 0, 0, { 0, 0, 0, 0 }, 2574, -640, 2161, 3584 },
};

/* 0x800F4784 */
EntitySpawn g_mandaEvent14Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x24, 0, 0, 0, { 0, 0, 0, 0 }, 2560, -800, 1856, 3328 },
};

/* 0x800F4798 */
SceneWord g_mandaEvent14CameraScript[61] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_mandaEvent14Slot0Spawn),
    SCENE_FOCUS_AT(2763, -912, 1755),
    SCENE_CAMERA_ANGLE(1382, 4048, 896),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(2558, -949, 2008),
    SCENE_CAMERA_ANGLE(3600, 3998, 896),

    SCENE_AT_CUE(1, 150),
    SCENE_SPAWN(g_mandaEvent14Slot1Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(2072, -1004, 2146),
    SCENE_CAMERA_ANGLE(3402, 4, 796),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(2824, -886, 2393),
    SCENE_CAMERA_ANGLE(172, 4, 796),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(2467, -920, 2116),
    SCENE_CAMERA_ANGLE(3600, 4048, 896),
    SCENE_END,
};
