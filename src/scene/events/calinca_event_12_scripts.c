#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns. */
/* 0x800ECD80 */
EntitySpawn g_calincaEvent12Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 1, 16, 0, { 0, 0, 0, 0 }, 64, 0, 144, 2880 },
};

/* 0x800ECD94 */
/* There is no SCENE_END here, but the timeline never reaches cue 1, so the script never reads past its end. */
SceneWord g_calincaEvent12CameraScript[38] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(20, -450, -260),
    SCENE_CAMERA_ANGLE(224, 512, 0),
    SCENE_SPAWN(g_calincaEvent12Entity),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-35, -129, 160),
    SCENE_CAMERA_ANGLE(1408, 48, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(176, -124, 212),
    SCENE_CAMERA_ANGLE(2048, 0, 0),
};
