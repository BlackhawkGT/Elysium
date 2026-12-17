#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_calbaniaEvent23Slot0Spawn[];
extern EntitySpawn g_calbaniaEvent23Slot1Spawn[];
extern EntitySpawn g_calbaniaEvent23Slot2Spawn[];
extern EntitySpawn g_calbaniaEvent23Slot3Spawn[];

/* 0x800FA7C0 */
SceneWord g_calbaniaEvent23Commands[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(325, -302, -274),
    SCENE_CAMERA_ANGLE(3577, 224, 380),
    SCENE_SPAWN(g_calbaniaEvent23Slot0Spawn),
    SCENE_SPAWN(g_calbaniaEvent23Slot1Spawn),
    SCENE_SPAWN(g_calbaniaEvent23Slot2Spawn),
    SCENE_SPAWN(g_calbaniaEvent23Slot3Spawn),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-214, -272, -433),
    SCENE_CAMERA_ANGLE(2288, 3968, 704),
    SCENE_END,
};
