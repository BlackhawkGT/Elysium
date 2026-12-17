#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"
#include "event_timeline.h"

/* Entities the camera script spawns. */
/* 0x800EF828 */
EntitySpawn g_calincaEvent4DCue7Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 1, 16, 0, { 0, 0, 0, 0 }, 304, -16, -112, 1024 },
};

/* 0x800EF83C */
EntitySpawn g_calincaEvent4DCue3Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 1, 27, 0, { 1, 0, 0, 0 }, 32, -16, -256, 1024 },
};

/* clang-format off */
/* 0x800EF850 */
EntitySpawn g_calincaEvent4DSlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x01, 1, 0, 0, { 0, 0, 0, 0 }, 32, -136, -243, 2048 },
};
/* clang-format on */

/* 0x800EF864 */
EntitySpawn g_calincaEvent4DSlot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 1, 3, 0, { 2, 0, 0, 0 }, -200, 0, -256, 3072 },
};

/* 0x800EF88C */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calincaEvent4DCameraScript[87] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(533, -244, -530),
    SCENE_CAMERA_ANGLE(3541, 102, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_calincaEvent4DCue7Entity),
    SCENE_SPAWN(g_calincaEvent4DCue3Entity),
    SCENE_SPAWN(g_calincaEvent4DSlot3Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(180, -240, -137),
    SCENE_CAMERA_ANGLE(2790, 175, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(323, -227, 65),
    SCENE_CAMERA_ANGLE(2198, 159, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(252, -176, -376),
    SCENE_CAMERA_ANGLE(70, 79, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(389, -375, 184),
    SCENE_CAMERA_ANGLE(2565, 246, -176),

    SCENE_AT_CUE(5, 30),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-64, -308, -235),
    SCENE_CAMERA_ANGLE(-1167, 967, 0),
    SCENE_SPAWN(g_calincaEvent4DSlot2Spawn),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(389, -375, 184),
    SCENE_CAMERA_ANGLE(2565, 246, -176),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calincaEvent4DTimeline follows on the PS1 */
};
