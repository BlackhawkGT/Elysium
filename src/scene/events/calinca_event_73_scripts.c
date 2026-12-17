#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"
#include "event_timeline.h"

/* Entities the camera script spawns. */
/* 0x800ECE90 */
EntitySpawn g_calincaEvent73Part1Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 2, 27, 0, { 0, 0, 0, 0 }, 208, -88, 144, 0 },
};

/* 0x800ECEA4 */
EntitySpawn g_calincaEvent73Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 2, 31, 0, { 1, 0, 0, 0 }, -192, 0, 112, 3792 },
};

/* clang-format off */
/* 0x800ECEB8 */
EntitySpawn g_calincaEvent73Part1Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x59, 0, 0, 0, { 0, 0, 0, 0 }, 216, -168, 192, 2048 },
};
/* clang-format on */

/* 0x800ECECC */
/* There is no SCENE_END here; the script runs on into the next table, whose first word reads as a wait until
   frame 589824. */
SceneWord g_calincaEvent73CameraScript[61] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(18, -160, -290),
    SCENE_CAMERA_ANGLE(1784, 80, 800),

    SCENE_AT_PART(1, 0),
    SCENE_FOCUS_AT(-220, -433, -212),
    SCENE_CAMERA_ANGLE(192, 448, 0),
    SCENE_SPAWN(g_calincaEvent73Part1Slot0Spawn),
    SCENE_SPAWN(g_calincaEvent73Entity),
    SCENE_SPAWN(g_calincaEvent73Part1Slot2Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, 51, -433, -237),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, 192, 448, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(127, -145, -23),
    SCENE_CAMERA_ANGLE(3568, 4064, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(15, -261, 37),
    SCENE_CAMERA_ANGLE(3552, 896, 0),
    TIMELINE_STEP_WORD(0, 0, 9), /* g_calincaEvent73Timeline follows on the PS1 */
};
