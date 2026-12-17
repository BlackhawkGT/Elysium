#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"
#include "event_timeline.h"

extern EntitySpawn g_calbaniaEvent11Slot2Spawn[];

/* Entities the camera script spawns. */
/* 0x800F1EA8 */
EntitySpawn g_calbaniaEvent11Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 2, 13, 0, { 0, 1, 0, 0 }, -1305, -640, 1713, 0 },
};

/* 0x800F1EBC */
EntitySpawn g_calbaniaEvent11Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 2, 17, 0, { 0, 0, 0, 0 }, -1376, -640, 1584, 2304 },
};

/* 0x800F1EF8 */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calbaniaEvent11CameraScript[65] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-1080, -777, 1398),
    SCENE_CAMERA_ANGLE(3617, 20, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_calbaniaEvent11Slot0Spawn),
    SCENE_SPAWN(g_calbaniaEvent11Slot1Spawn),
    SCENE_SPAWN(g_calbaniaEvent11Slot2Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-1628, -761, 1689),
    SCENE_CAMERA_ANGLE(1121, 4, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-981, -926, 1547),
    SCENE_CAMERA_ANGLE(3324, 304, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-1526, -798, 1746),
    SCENE_CAMERA_ANGLE(1516, 192, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-1670, -734, 1613),
    SCENE_CAMERA_ANGLE(956, 0, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calbaniaEvent11Timeline follows on the PS1 */
};
