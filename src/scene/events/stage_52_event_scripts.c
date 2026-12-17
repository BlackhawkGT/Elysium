#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

extern EntitySpawn g_stage52EventSlot6Spawn[];

/* Entities the camera script spawns. */
/* 0x800F9A34 */
EntitySpawn g_stage52EventSlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x75, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -448, 0 },
};

/* 0x800F9A48 */
EntitySpawn g_stage52EventSlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x5A, 0, 0, 0, { 0, 0, 0, 0 }, 128, 0, 144, 0 },
};

/* clang-format off */
/* 0x800F9A5C */
EntitySpawn g_stage52EventSlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 2, SPAWN_ACTOR, 0x00, 0x4C, 0, 0, 0, { 0, 0, 0, 0 }, 0, -320, 1696, 2048 },
};
/* clang-format on */

/* 0x800F9A70 */
EntitySpawn g_stage52EventSlot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x68, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -432, 2048 },
};

/* clang-format off */
/* 0x800F9A84 */
EntitySpawn g_stage52EventSlot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 4, SPAWN_ACTOR, 0x00, 0x4C, 0, 1, 0, { 0, 0, 0, 0 }, 2560, -183, 1280, 3072 },
};
/* clang-format on */

/* 0x800F9A98 */
EntitySpawn g_stage52EventSlot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x80, 0, 0, 0, { 0, 0, 0, 0 }, 7040, -1280, 3136, 2560 },
};

/* 0x800F9AE8 */
EntitySpawn g_stage52EventSlot9Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x68, 0, 1, 0, { 0, 0, 0, 0 }, 128, 0, -192, 2048 },
};

/* 0x800F9AFC */
EntitySpawn g_stage52EventSlot10Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x00, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, 128, 0, -192, 2048 },
};

/* 0x800F9B10 */
EntitySpawn g_stage52EventSlot11Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 64, 0, 152, 0 },
};

/* 0x800F9B24 */
EntitySpawn g_stage52EventSlot12Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, -96, 0, -32, 3328 },
};

/* 0x800F9B38 */
EntitySpawn g_stage52EventSlot13Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, -80, 0, 96, 3328 },
};

/* clang-format off */
/* 0x800F9B74 */
EntitySpawn g_stage52EventSlot16Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_UNIT, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE | 0x02, 0x21, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* 0x800F9BB0 */
SceneWord g_stage52EventCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage52EventSlot0Spawn),
    SCENE_SPAWN(g_stage52EventSlot1Spawn),
    SCENE_MAP_SCALE(2),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_AT(0, -120, -448),
    SCENE_CAMERA_AT(0, -168, -664),

    SCENE_AT_CUE(0, 400),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, 0, -16, -448),

    SCENE_AT_CUE(0, 580),
    SCENE_FOCUS_AT(0, -16, -448),
    SCENE_CAMERA_AT(0, -168, -644),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_stage52EventSlot2Spawn),
    SCENE_MAP_SCALE(1),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_AT(-144, -320, 1696),
    SCENE_CAMERA_ANGLE(320, 0, 1536),

    SCENE_AT_CUE(1, 60),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(2, 0, -168, 16),
    SCENE_CAMERA_ANGLE(720, -32, 144),

    SCENE_AT_CUE(1, 500),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_ON_ENTITY(2, -160, -180, 0),
    SCENE_CAMERA_ANGLE(128, -112, 640),

    SCENE_AT_CUE(1, 670),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(2, 0, -176, 0),
    SCENE_CAMERA_ANGLE(1492, -64, 112),

    SCENE_AT_CUE(1, 2000),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(2, 0, -168, 16),
    SCENE_CAMERA_ANGLE(629, -55, 144),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage52EventSlot3Spawn),
    SCENE_SPAWN(g_stage52EventSlot16Spawn),
    SCENE_FOCUS_ON_ENTITY(3, 0, -136, 0),
    SCENE_CAMERA_ANGLE(2048, 192, 152),

    SCENE_AT_CUE(2, 220),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-16, -176, -124),
    SCENE_CAMERA_ANGLE(2420, 336, 432),

    SCENE_AT_CUE(2, 570),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(0, -140, -112),
    SCENE_CAMERA_ANGLE(3712, -64, 588),

    SCENE_AT_CUE(2, 790),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(0, -161, -126),
    SCENE_CAMERA_ANGLE(2048, 306, 112),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_stage52EventSlot4Spawn),
    SCENE_SPAWN(g_stage52EventSlot5Spawn),
    SCENE_FOCUS_ON_ENTITY(4, -48, -176, 128),
    SCENE_CAMERA_ANGLE(1040, -116, 512),

    SCENE_AT_CUE(3, 620),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage52EventSlot5Spawn),
    SCENE_FOCUS_ON_ENTITY(4, 0, -168, 0),
    SCENE_CAMERA_ANGLE(1436, -32, 148),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage52EventSlot6Spawn),
    SCENE_SPAWN(g_stage52EventSlot16Spawn),
    SCENE_FOCUS_AT(128, -144, 108),
    SCENE_CAMERA_ANGLE(3696, -32, 540),

    SCENE_AT_CUE(4, 110),
    SCENE_FOCUS_ON_PLAYER(-16, -156, -8),
    SCENE_CAMERA_ANGLE(3808, -192, 128),

    SCENE_AT_CUE(4, 200),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(6, 0, -176, 0),
    SCENE_CAMERA_ANGLE(1296, -128, 132),

    SCENE_AT_CUE(4, 360),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 150, 0, -128, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 150, 1548, 0, 320),

    SCENE_AT_CUE(4, 560),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(6, 0, -176, 0),
    SCENE_CAMERA_ANGLE(2048, 112, 120),

    SCENE_AT_CUE(4, 1120),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(128, -128, 32),
    SCENE_CAMERA_ANGLE(-320, 128, 664),

    SCENE_AT_CUE(4, 1200),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, 128, -92, 32),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, -284, 0, 472),

    SCENE_AT_CUE(4, 1420),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_PLAYER(-8, -80, -64),
    SCENE_CAMERA_ANGLE(-384, 276, 160),

    SCENE_AT_CUE(4, 1600),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage52EventSlot9Spawn),
    SCENE_FOCUS_AT(104, -84, -64),
    SCENE_CAMERA_ANGLE(3688, 32, 524),

    SCENE_AT_CUE(4, 1860),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(96, -60, -8),
    SCENE_CAMERA_ANGLE(2380, 0, 392),

    SCENE_AT_CUE(4, 2400),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(9, 0, -156, 16),
    SCENE_CAMERA_ANGLE(2256, -144, 100),

    SCENE_AT_CUE(4, 2850),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(268, -124, 152),
    SCENE_CAMERA_ANGLE(2576, 208, 348),

    SCENE_AT_CUE(4, 3640),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(128, -104, -64),
    SCENE_CAMERA_ANGLE(3776, 32, 524),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage52EventSlot10Spawn),
    SCENE_SPAWN(g_stage52EventSlot11Spawn),
    SCENE_SPAWN(g_stage52EventSlot12Spawn),
    SCENE_SPAWN(g_stage52EventSlot13Spawn),
    SCENE_FOCUS_AT(128, -104, -64),
    SCENE_CAMERA_ANGLE(3776, 32, 524),

    SCENE_AT_CUE(5, 100),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(48, -104, -64),
    SCENE_CAMERA_ANGLE(2432, -52, 448),

    SCENE_AT_CUE(5, 390),
    SCENE_FOCUS_ON_ENTITY(10, 0, -148, 24),
    SCENE_CAMERA_ANGLE(2432, -64, 112),

    SCENE_AT_CUE(5, 690),
    SCENE_FOCUS_AT(48, -104, -64),
    SCENE_CAMERA_ANGLE(2432, -52, 448),

    SCENE_AT_CUE(5, 1050),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage52EventSlot10Spawn),
    SCENE_FOCUS_ON_ENTITY(12, 52, -148, 0),
    SCENE_CAMERA_ANGLE(3592, -52, 176),

    SCENE_AT_CUE(5, 1860),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-32, -124, 44),
    SCENE_CAMERA_ANGLE(2656, -16, 444),

    SCENE_AT_CUE(5, 2290),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(128, -84, 92),
    SCENE_CAMERA_ANGLE(2908, 64, 136),
    SCENE_END,
};
