#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_saulKadaRuinsEvent43HoverGustaff[];
extern EntitySpawn g_saulKadaRuinsEvent43Slot1Servbot[];
extern EntitySpawn g_saulKadaRuinsEvent43Slot2Servbot[];
extern EntitySpawn g_saulKadaRuinsEvent43Entities[];

/* 0x801076A8 */
SceneWord g_saulKadaRuinsEvent43CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(215, -576, 510),
    SCENE_CAMERA_ANGLE(1024, 368, 912),
    SCENE_SPAWN(g_saulKadaRuinsEvent43HoverGustaff),
    SCENE_SPAWN(g_saulKadaRuinsEvent43Slot1Servbot),
    SCENE_SPAWN(g_saulKadaRuinsEvent43Slot2Servbot),
    SCENE_SPAWN(g_saulKadaRuinsEvent43Entities),
    SCENE_SPAWN(&g_saulKadaRuinsEvent43Entities[1]),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(529, -176, 725),
    SCENE_CAMERA_ANGLE(2592, 416, 912),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-185, -176, -38),
    SCENE_CAMERA_ANGLE(2512, 4048, 912),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-171, -112, 174),
    SCENE_CAMERA_ANGLE(2656, 4080, 912),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(-635, -32, 512),
    SCENE_CAMERA_ANGLE(1024, 96, 912),
    SCENE_END,
};
