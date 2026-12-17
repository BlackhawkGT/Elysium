#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"
#include "event_timeline.h"

/* Entities the camera script spawns. */
/* 0x800F2620 */
EntitySpawn g_calincaEvent72Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 3, 16, 0, { 0, 0, 0, 0 }, 4912, 0, -7072, 704 },
};

/* 0x800F2634 */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calincaEvent72CameraScript[32] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(4660, -420, -9370),
    SCENE_CAMERA_ANGLE(80, 80, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_calincaEvent72Slot0Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(4710, -170, -7320),
    SCENE_CAMERA_ANGLE(4430, 100, 0),

    SCENE_AT_CUE(2, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calincaEvent72Timeline follows on the PS1 */
};
