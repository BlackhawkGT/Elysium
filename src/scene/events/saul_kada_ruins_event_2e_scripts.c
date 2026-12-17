#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_saulKadaRuinsEvent2EStalactite[];
extern EntitySpawn g_saulKadaRuinsEvent2EHoverGustaff[];
extern EntitySpawn g_saulKadaRuinsEvent2ESpawn3[];

/* 0x80101354 */
SceneWord g_saulKadaRuinsEvent2ECameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-1222, -240, 318),
    SCENE_CAMERA_ANGLE(1904, 80, 704),
    SCENE_SPAWN(g_saulKadaRuinsEvent2EStalactite),
    SCENE_SPAWN(g_saulKadaRuinsEvent2EHoverGustaff),
    SCENE_SPAWN(g_saulKadaRuinsEvent2ESpawn3),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-1038, -176, 977),
    SCENE_CAMERA_ANGLE(1984, 4000, 656),
    SCENE_END,
};
