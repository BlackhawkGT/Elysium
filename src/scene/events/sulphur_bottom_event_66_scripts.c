#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_sulphurBottomEvent66Slot0Spawn[];
extern EntitySpawn g_sulphurBottomEvent66Slot1Spawn[];
extern EntitySpawn g_sulphurBottomEvent66Slot2Spawn[];

/* 0x800EDE34 */
SceneWord g_sulphurBottomEvent66CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_sulphurBottomEvent66Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent66Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomEvent66Slot2Spawn),
    SCENE_FOCUS_ON_ENTITY(0, 184, -92, -64),
    SCENE_CAMERA_ANGLE(656, 120, 608),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, -108, -164, 0),
    SCENE_CAMERA_ANGLE(-2272, 264, 300),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(0, -16, -112, 0),
    SCENE_CAMERA_ANGLE(-384, 160, 256),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 0, -128, -112),
    SCENE_CAMERA_ANGLE(-64, 32, 384),
    SCENE_END,
};
