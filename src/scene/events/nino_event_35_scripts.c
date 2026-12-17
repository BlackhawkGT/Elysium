#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoEvent35Slot0Spawn[];
extern EntitySpawn g_ninoEvent35Slot1Spawn[];
extern EntitySpawn g_ninoEvent35Slot2Spawn[];
extern EntitySpawn g_ninoEvent35Slot3Spawn[];
extern EntitySpawn g_ninoEvent35Slot4Spawn[];

/* 0x801054F8 */
SceneWord g_ninoEvent35CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_ninoEvent35Slot0Spawn),
    SCENE_SPAWN(g_ninoEvent35Slot1Spawn),
    SCENE_SPAWN(g_ninoEvent35Slot2Spawn),
    SCENE_SPAWN(g_ninoEvent35Slot3Spawn),
    SCENE_FOCUS_ON_PLAYER(-115, -29, 328),
    SCENE_CAMERA_ANGLE(3891, 191, 656),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-614, -2368, -2804),
    SCENE_CAMERA_ANGLE(3462, 0, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_ninoEvent35Slot4Spawn),
    SCENE_FOCUS_AT(-852, -2744, 24),
    SCENE_CAMERA_ANGLE(2342, -208, 704),

    SCENE_AT_CUE(2, 110),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, -852, -2168, 24),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 2342, 48, 704),
    SCENE_END,
};
