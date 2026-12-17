#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns. */
/* 0x800FBEA4 */
EntitySpawn g_ninoRuinsEvent5FUnderwaterMidosus[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x76, 2, 0, 0, { 0, 0, 0, 0 }, 768, -256, -1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x76, 2, 0, 0, { 0, 0, 0, 0 }, 560, -256, 720, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x76, 2, 0, 0, { 0, 0, 0, 0 }, -512, -256, 0, 0 },
};

/* 0x800FBEE0 */
EntitySpawn g_ninoRuinsEvent5FMidosus[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x76, 2, 0, 0, { 1, 0, 0, 0 }, 768, -256, -1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x76, 2, 0, 0, { 1, 0, 0, 0 }, 560, -256, 720, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x76, 2, 0, 0, { 1, 0, 0, 0 }, -512, -256, 0, 0 },
};

/* 0x800FBF1C */
/* There is no SCENE_END here, but the timeline never reaches cue 3, so the script never reads past its end. */
SceneWord g_ninoRuinsEvent5FUnderwaterCameraCommands[44] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-2662, -126, 235),
    SCENE_CAMERA_ANGLE(1302, 48, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_ninoRuinsEvent5FUnderwaterMidosus),
    SCENE_SPAWN(&g_ninoRuinsEvent5FUnderwaterMidosus[1]),
    SCENE_SPAWN(&g_ninoRuinsEvent5FUnderwaterMidosus[2]),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 100, -1185, -558, 727),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 100, 1318, 144, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-755, -334, 118),
    SCENE_CAMERA_ANGLE(1062, 80, 0),

    SCENE_AT_CUE(3, 0),
};

/* 0x800FBFCC */
/* There is no SCENE_END here, but the timeline never reaches cue 3, so the script never reads past its end. */
SceneWord g_ninoRuinsEvent5FCameraCommands[44] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-2662, -126, 235),
    SCENE_CAMERA_ANGLE(1302, 48, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_ninoRuinsEvent5FMidosus),
    SCENE_SPAWN(&g_ninoRuinsEvent5FMidosus[1]),
    SCENE_SPAWN(&g_ninoRuinsEvent5FMidosus[2]),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 180, 1174, -750, 1770),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 180, 2326, 144, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-1198, -334, 58),
    SCENE_CAMERA_ANGLE(1078, 64, 0),

    SCENE_AT_CUE(3, 0),
};
