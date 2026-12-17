#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"
#include "event_timeline.h"

/* Entities the camera script spawns. */
/* 0x800F1D8C */
EntitySpawn g_calbaniaEvent10Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 1, 17, 0, { 0, 0, 0, 0 }, 896, -640, 256, 3072 },
};

/* 0x800F1DA0 */
EntitySpawn g_calbaniaEvent10Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 1, 18, 0, { 0, 0, 0, 0 }, 487, -640, -170, 2816 },
};

/* 0x800F1DB4 */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calbaniaEvent10CameraScript[33] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(633, -896, -324),
    SCENE_CAMERA_ANGLE(624, 144, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_calbaniaEvent10Slot0Spawn),
    SCENE_SPAWN(g_calbaniaEvent10Slot1Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(1653, -733, 202),
    SCENE_CAMERA_ANGLE(3153, 4084, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calbaniaEvent10Timeline follows on the PS1 */
};
