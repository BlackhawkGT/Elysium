#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_sulphurBottomEvent64Slot0Spawn[];
extern EntitySpawn g_sulphurBottomEvent64Slot1Spawn[];
extern EntitySpawn g_sulphurBottomEvent64Slot2Spawn[];
extern EntitySpawn g_sulphurBottomEvent64RepeatSlot0Spawn[];

/* 0x800EDA90 */
SceneWord g_sulphurBottomEvent64CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_sulphurBottomEvent64Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent64Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent64Slot2Spawn),
    SCENE_FOCUS_ON_ENTITY(0, 128, -128, -24),
    SCENE_CAMERA_ANGLE(384, 192, 624),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, -80, -108, 0),
    SCENE_CAMERA_ANGLE(-208, 104, 464),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(0, 0, -128, 0),
    SCENE_CAMERA_ANGLE(228, 144, 264),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 0, -128, 0),
    SCENE_CAMERA_ANGLE(-176, 16, 608),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(0, 0, -128, 0),
    SCENE_CAMERA_ANGLE(0, 64, 256),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 0, -128, 0),
    SCENE_CAMERA_ANGLE(96, 64, 432),
    SCENE_END,
};

/* 0x800EDB9C */
SceneWord g_sulphurBottomEvent64PokteCameraScript[] = {
    SCENE_AT_CUE(6, 0), SCENE_MAP_SCALE(1), SCENE_FOCUS_ON_ENTITY(0, 0, -144, 0), SCENE_CAMERA_ANGLE(1564, 152, 280),

    SCENE_AT_CUE(7, 0), SCENE_MAP_SCALE(1), SCENE_FOCUS_ON_ENTITY(1, 0, -172, 0), SCENE_CAMERA_ANGLE(112, 60, 252),
    SCENE_END,
};

/* 0x800EDC4C */
SceneWord g_sulphurBottomEvent64RepeatCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_sulphurBottomEvent64RepeatSlot0Spawn),
    SCENE_FOCUS_ON_ENTITY(0, 0, -140, 124),
    SCENE_CAMERA_ANGLE(2332, 64, 156),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(0, 0, -139, 0),
    SCENE_CAMERA_ANGLE(2048, 32, 144),
    SCENE_END,
};
