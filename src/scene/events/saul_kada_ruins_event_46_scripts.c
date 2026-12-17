#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x80107CEC */
EntitySpawn g_saulKadaRuinsEvent46Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x48, 3, 0, 0, { 0, 0, 0, 0 }, 768, -128, 640, 0 },
};

/* 0x80107D14 */
EntitySpawn g_saulKadaRuinsEvent46Entities[4] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    /* palette fade */
    { ENTITY_ACTIVE, 1, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 11, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
};

/* 0x80107D78 */
SceneWord g_saulKadaRuinsEvent46CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(766, -160, 63),
    SCENE_CAMERA_ANGLE(0, 0, 144),
    SCENE_SPAWN(g_saulKadaRuinsEvent46Slot0Spawn),
    SCENE_SPAWN(&g_saulKadaRuinsEvent46Entities[0]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent46Entities[1]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent46Entities[2]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent46Entities[3]),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 50, 766, -160, -257),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(282, -240, 1934),
    SCENE_CAMERA_ANGLE(1872, 0, 144),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-182, -1296, -288),
    SCENE_CAMERA_ANGLE(688, 544, 144),
    SCENE_END,
};
