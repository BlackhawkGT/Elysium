#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoEvent34Slot2Spawn[];
extern EntitySpawn g_ninoEvent34Slot3Spawn[];
extern EntitySpawn g_ninoEvent34Slot4Spawn[];
extern EntitySpawn g_ninoEvent34Slot0Spawn[];
extern EntitySpawn g_ninoEvent34Slot5Spawn[];

/* 0x8010624C */
SceneWord g_ninoEvent34CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent34Slot2Spawn),
    SCENE_SPAWN(g_ninoEvent34Slot3Spawn),
    SCENE_SPAWN(g_ninoEvent34Slot4Spawn),
    SCENE_SPAWN(g_ninoEvent34Slot0Spawn),
    SCENE_FOCUS_AT(828, -2238, 910),
    SCENE_CAMERA_ANGLE(1416, 3976, 647),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_ON_ENTITY(2, 196, -240, -148),
    SCENE_CAMERA_ANGLE(3176, 24, 696),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_ninoEvent34Slot5Spawn),
    SCENE_FOCUS_AT(728, -2308, -328),
    SCENE_CAMERA_ANGLE(2920, 3906, 696),
    SCENE_END,
};
