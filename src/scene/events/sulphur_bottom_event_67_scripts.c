#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_sulphurBottomEvent67Slot0Spawn[];
extern EntitySpawn g_sulphurBottomEvent67Slot1Spawn[];
extern EntitySpawn g_sulphurBottomEvent67Slot2Spawn[];

/* 0x800EDF60 */
SceneWord g_sulphurBottomEvent67CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_sulphurBottomEvent67Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent67Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent67Slot2Spawn),
    SCENE_FOCUS_ON_ENTITY(0, 108, -100, 0),
    SCENE_CAMERA_ANGLE(272, 348, 920),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 0, -148, 0),
    SCENE_CAMERA_ANGLE(0, 144, 276),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(0, 0, -128, 0),
    SCENE_CAMERA_ANGLE(-128, 64, 240),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, -12, -128, -112),
    SCENE_CAMERA_ANGLE(-800, -80, 416),
    SCENE_END,
};
