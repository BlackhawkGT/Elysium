#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x80107868 */
EntitySpawn g_saulKadaRuinsEvent44Entities[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x00, 0x1E, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 19, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 11, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x801078CC */
EntitySpawn g_saulKadaRuinsEvent44Slot5Spawn[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 1, 0, 0, 0 }, 512, -1088, 2176, 0 },
};

/* 0x801078E0 */
EntitySpawn g_saulKadaRuinsEvent44Slot6Spawn[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x13, 0, 0, 0, { 115, 0, 66, 3 }, 512, -928, 2176, 0 },
};

/* 0x801078F4 */
EntitySpawn g_saulKadaRuinsEvent44Slot7Spawn[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_ACTOR, 0x00, 0x48, 2, 0, 0, { 0, 0, 0, 0 }, 256, -256, -3072, 2048 },
};

/* 0x80107930 */
SceneWord g_saulKadaRuinsEvent44CameraScript[97] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(418, -192, -2438),
    SCENE_CAMERA_ANGLE(1936, 4032, 656),
    SCENE_SPAWN(g_saulKadaRuinsEvent44Entities),
    SCENE_SPAWN(&g_saulKadaRuinsEvent44Entities[1]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent44Entities[2]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent44Entities[3]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent44Entities[4]),
    SCENE_SPAWN(g_saulKadaRuinsEvent44Slot5Spawn),
    SCENE_SPAWN(g_saulKadaRuinsEvent44Slot6Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(489, 0, -2907),
    SCENE_CAMERA_ANGLE(2048, 256, 832),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(399, -256, -2218),
    SCENE_CAMERA_ANGLE(128, 3968, 720),

    SCENE_AT_CUE(2, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, 538, -960, 1600),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, -16, 3952, 720),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(779, -288, -2265),
    SCENE_CAMERA_ANGLE(1024, 3968, 720),
    SCENE_SPAWN(g_saulKadaRuinsEvent44Slot7Spawn),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(575, -272, -1831),
    SCENE_CAMERA_ANGLE(4048, 3952, 720),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(167, -1248, 1748),
    SCENE_CAMERA_ANGLE(448, 368, 560),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(514, -1088, 2204),
    SCENE_CAMERA_ANGLE(16, 4064, 544),
    SCENE_END,
};
