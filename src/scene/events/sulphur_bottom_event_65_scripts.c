#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_sulphurBottomEvent65Slot0Spawn[];
extern EntitySpawn g_sulphurBottomEvent65Slot1Spawn[];
extern EntitySpawn g_sulphurBottomEvent65Slot2Spawn[];

/* 0x800EDD08 */
SceneWord g_sulphurBottomEvent65CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_sulphurBottomEvent65Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent65Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent65Slot2Spawn),
    SCENE_FOCUS_ON_ENTITY(0, 180, -160, 0),
    SCENE_CAMERA_ANGLE(396, -112, 600),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 0, -172, 0),
    SCENE_CAMERA_ANGLE(-19, 72, 212),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(0, 24, -128, 0),
    SCENE_CAMERA_ANGLE(120, 12, 256),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 0, -128, -112),
    SCENE_CAMERA_ANGLE(-608, 208, 512),
    SCENE_END,
};
