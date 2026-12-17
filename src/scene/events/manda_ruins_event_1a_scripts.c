#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns. */
/* 0x80107180 */
EntitySpawn g_mandaRuinsEvent1ASlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x24, 1, 0, 0, { 0, 0, 0, 0 }, 2112, -448, 0, 3072 },
};

/* 0x80107194 */
EntitySpawn g_mandaRuinsEvent1ASlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x2B, 1, 0, 0, { 0, 0, 0, 0 }, 1536, -4096, -1024, 2432 },
};

/* 0x8010720C */
SceneWord g_mandaRuinsEvent1ACameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_PLACE_PLAYER(2560, -192, 0, 3072),
    SCENE_FOCUS_AT(2844, -336, 296),
    SCENE_CAMERA_ANGLE(714, 48, 1024),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_mandaRuinsEvent1ASlot0Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(1808, -432, -264),
    SCENE_CAMERA_ANGLE(2810, 4016, 1024),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(1354, -528, -245),
    SCENE_CAMERA_ANGLE(2890, 4032, 1024),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(1808, -432, -264),
    SCENE_CAMERA_ANGLE(2810, 4016, 1024),

    SCENE_AT_CUE(5, 0),
    SCENE_PLACE_PLAYER(2304, -192, 256, 1664),
    SCENE_FOCUS_AT(2035, -490, -195),
    SCENE_CAMERA_ANGLE(2218, 3925, 1024),

    SCENE_AT_CUE(5, 30),
    SCENE_SPAWN(g_mandaRuinsEvent1ASlot1Spawn),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(1555, -586, -1094),
    SCENE_CAMERA_ANGLE(2186, 37, 1024),
    SCENE_END,
};
