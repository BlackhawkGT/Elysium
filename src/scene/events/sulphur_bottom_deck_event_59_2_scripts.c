#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x800F9B88 */
EntitySpawn g_sulphurBottomDeckEvent59Part0Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, -512, 0, 256, 0 },
};

/* 0x800F9B9C */
EntitySpawn g_sulphurBottomDeckEvent59Part0Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, -384, 0, 16, 1024 },
};

/* 0x800F9BB0 */
EntitySpawn g_sulphurBottomDeckEvent59Jakko[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, -480, 0, -1184, 2048 },
};

/* 0x800F9BC4 */
EntitySpawn g_sulphurBottomDeckEvent59Part0Slot3Spawn[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800F9BD8 */
EntitySpawn g_sulphurBottomDeckEvent59Part0Slot4Spawn[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 3, 0, { 32, 16, 0, 64 }, 146, -116, 123, 0 },
};

/* 0x800F9BEC */
EntitySpawn g_sulphurBottomDeckEvent59Part1Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 1, 0, { 0, 0, 0, 0 }, -304, -384, 336, 0 },
};

/* 0x800F9C00 */
EntitySpawn g_sulphurBottomDeckEvent59Part1Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 1, 0, { 0, 0, 0, 0 }, 304, -384, 336, 0 },
};

/* 0x800F9C14 */
EntitySpawn g_sulphurBottomDeckEvent59Part1Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 1, 0, { 0, 0, 0, 0 }, -304, -384, -336, 512 },
};

/* 0x800F9C28 */
EntitySpawn g_sulphurBottomDeckEvent59Part1Slot3Spawn[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 3, 0, { 32, 32, 0, 64 }, -304, -384, 336, 0 },
};

/* 0x800F9C3C */
EntitySpawn g_sulphurBottomDeckEvent59Part1Slot4Spawn[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 3, 0, { 32, 32, 0, 64 }, 304, -384, 336, 0 },
};

/* 0x800F9C50 */
EntitySpawn g_sulphurBottomDeckEvent59Part1Slot5Spawn[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 3, 0, { 32, 32, 0, 64 }, -304, -384, -336, 0 },
};

/* 0x800F9C64 */
EntitySpawn g_sulphurBottomDeckEvent59Part2Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, 309, 0, 128, 1024 },
};

/* 0x800F9C78 */
EntitySpawn g_sulphurBottomDeckEvent59Part2Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, 256, 0, -96, 2048 },
};

/* 0x800F9C8C */
EntitySpawn g_sulphurBottomDeckEvent59Part2Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x02, 0, 1, 0, { 0, 0, 0, 0 }, 144, 0, 0, 3072 },
};

/* 0x800F9CA0 */
EntitySpawn g_sulphurBottomDeckEvent59Part2Slot3Spawn[2] = {
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 3, 0, { 32, 16, 1, 64 }, 146, -116, 123, 0 },
};

/* 0x800F9CC8 */
EntitySpawn g_sulphurBottomDeckEvent59Part3Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x75, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -384, 2048 },
};

/* 0x800F9CDC */
EntitySpawn g_sulphurBottomDeckEvent59Part4Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 309, 0, 160, 1024 },
};

/* 0x800F9CF0 */
EntitySpawn g_sulphurBottomDeckEvent59Part4Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x1A, 0, 2, 0, { 0, 0, 0, 0 }, 256, 0, -32, 2048 },
};

/* 0x800F9D04 */
EntitySpawn g_sulphurBottomDeckEvent59Part4Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x02, 0, 2, 0, { 0, 0, 0, 0 }, 144, 0, 64, 3072 },
};

/* 0x800F9D18 */
EntitySpawn g_sulphurBottomDeckEvent59Part4Slot3Spawn[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800F9D2C */
EntitySpawn g_sulphurBottomDeckEvent59Part4Slot4Spawn[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800F9D40 */
EntitySpawn g_sulphurBottomDeckEvent59Part5Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x27, 0, 0, 0, { 0, 0, 0, 0 }, 0, 4096, 0, 0 },
};

/* 0x800F9D68 */
EntitySpawn g_sulphurBottomDeckEvent59Part6Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x09, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -64, 0 },
};

/* 0x800F9D7C */
EntitySpawn g_sulphurBottomDeckEvent59Part6Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x50, 0, 0, 0, { 0, 0, 0, 0 }, -100, 0, -214, 2560 },
};

/* 0x800F9D90 */
EntitySpawn g_sulphurBottomDeckEvent59Part6Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x72, 0, 0, 0, { 0, 0, 0, 0 }, -64, 0, -36, 0 },
};

/* 0x800F9DA4 */
EntitySpawn g_sulphurBottomDeckEvent59Part7Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -162, 0, -93, 0 },
};

/* 0x800F9DB8 */
EntitySpawn g_sulphurBottomDeckEvent59Part7Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x68, 0, 0, 0, { 0, 0, 0, 0 }, -162, 0, -93, 0 },
};

/* 0x800F9DCC */
EntitySpawn g_sulphurBottomDeckEvent59Part7Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 6, 0, { 128, 128, 128, 6 }, 0, 0, 0, 0 },
};

/* 0x800F9DE0 */
EntitySpawn g_sulphurBottomDeckEvent59Part8Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x09, 0, 1, 0, { 0, 0, 0, 0 }, 8, 0, -64, 0 },
};

/* 0x800F9DF4 */
EntitySpawn g_sulphurBottomDeckEvent59Part8Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x50, 0, 1, 0, { 0, 0, 0, 0 }, 64, 0, 98, 256 },
};

/* 0x800F9E08 */
EntitySpawn g_sulphurBottomDeckEvent59Part8Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x72, 0, 1, 0, { 0, 0, 0, 0 }, -64, 0, -36, 0 },
};

/* 0x800F9E1C */
EntitySpawn g_sulphurBottomDeckEvent59Part8Slot3Spawn[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x00, 0x0B, 0, 0, 0, { 0, 0, 0, 0 }, 48, -20, -88, 0 },
};

/* 0x800F9E30 */
EntitySpawn g_sulphurBottomDeckEvent59Part9Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x3F, 0, 1, 0, { 0, 0, 0, 0 }, -224, -2336, 0, 3072 },
};

/* 0x800F9E44 */
EntitySpawn g_sulphurBottomDeckEvent59Part9Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x3F, 0, 0, 0, { 0, 0, 0, 0 }, 1064, -1872, 0, 3072 },
};

/* 0x800F9E58 */
EntitySpawn g_sulphurBottomDeckEvent59Part9Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 6, 0, { 32, 32, 0, 0 }, 304, -2336, 0, 0 },
};

/* 0x800F9E6C */
EntitySpawn g_sulphurBottomDeckEvent59Part9Slot3Spawn[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x20, 0, 6, 0, { 0, 0, 1, 0 }, 616, -2192, 0, 0 },
};

/* 0x800F9EA8 */
SceneWord g_sulphurBottomDeckEvent59CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-416, -208, -1013),
    SCENE_CAMERA_ANGLE(1760, 4016, 704),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part0Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part0Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part0Slot3Spawn),

    SCENE_AT_CUE(0, 118),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -410, -208, -138),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 1760, 4016, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(339, -192, -241),
    SCENE_CAMERA_ANGLE(1808, 4032, 688),

    SCENE_AT_CUE(1, 1058),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part0Slot4Spawn),

    SCENE_AT_PART(1, 0),
    SCENE_FOCUS_AT(-519, -176, -223),
    SCENE_CAMERA_ANGLE(664, 0, 704),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 80, -519, -416, -223),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 80, 664, 0, 704),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part0Slot0Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part0Slot1Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Jakko),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part0Slot3Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part0Slot4Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part1Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part1Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part1Slot2Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part1Slot3Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part1Slot4Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part1Slot5Spawn),

    SCENE_AT_PART(2, 0),
    SCENE_FOCUS_AT(339, -192, -241),
    SCENE_CAMERA_ANGLE(1808, 4032, 688),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part1Slot0Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part1Slot1Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part1Slot2Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part1Slot3Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part1Slot4Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part1Slot5Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part2Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part2Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part2Slot2Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part2Slot3Spawn),

    SCENE_AT_PART(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(0, -100, -855),
    SCENE_CAMERA_ANGLE(2048, 4016, 640),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part2Slot0Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part2Slot1Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part2Slot2Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part2Slot3Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part3Slot0Spawn),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 130, 0, -160, -855),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 130, 2048, 4016, 640),

    SCENE_AT_CUE(0, 131),
    SCENE_FOCUS_AT(-486, -112, -650),
    SCENE_CAMERA_ANGLE(2736, 0, 640),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 120, -486, -144, -650),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 120, 2736, 0, 640),

    SCENE_AT_CUE(0, 280),
    SCENE_FOCUS_AT(0, -208, -855),
    SCENE_CAMERA_ANGLE(2048, 4016, 640),

    SCENE_AT_CUE(0, 660),
    SCENE_FOCUS_AT(0, -208, -935),
    SCENE_CAMERA_ANGLE(2048, 4032, 640),

    SCENE_AT_PART(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-29, -272, 165),
    SCENE_CAMERA_ANGLE(3232, 3888, 640),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part3Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part4Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part4Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part4Slot2Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part4Slot3Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(468, -208, 16),
    SCENE_CAMERA_ANGLE(1264, 3904, 640),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 120, 468, -320, 16),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 120, 1264, 3904, 640),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(946, -304, 56),
    SCENE_CAMERA_ANGLE(1264, 3904, 640),
    SCENE_PLACE_PLAYER(0, 0, 0, 0),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part4Slot1Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part4Slot2Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part4Slot3Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part4Slot4Spawn),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 60, 946, -368, 56),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 60, 1264, 3904, 640),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(353, -136, 279),
    SCENE_CAMERA_ANGLE(1232, 3968, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 5, 413, -168, 255),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 5, 1232, 3968, 0),

    SCENE_AT_PART(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(5298, 1496, -9457),
    SCENE_CAMERA_ANGLE(3680, 208, 0),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part4Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part5Slot0Spawn),

    SCENE_AT_PART(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-457, 48, -410),
    SCENE_CAMERA_ANGLE(2688, 192, 704),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part6Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part6Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part6Slot2Spawn),

    SCENE_AT_CUE(0, 275),
    SCENE_FOCUS_AT(91, -144, -212),
    SCENE_CAMERA_ANGLE(3648, 160, -32),

    SCENE_AT_CUE(0, 650),
    SCENE_FOCUS_AT(69, -103, -190),
    SCENE_CAMERA_ANGLE(3728, 32, -25),

    SCENE_AT_PART(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(141, -80, -379),
    SCENE_CAMERA_ANGLE(3568, 4016, -192),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part6Slot0Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part6Slot1Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part6Slot2Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part7Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part7Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part7Slot2Spawn),

    SCENE_AT_CUE(0, 108),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part7Slot2Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-251, -368, -358),
    SCENE_CAMERA_ANGLE(288, 464, -192),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(265, -16, 235),
    SCENE_CAMERA_ANGLE(2608, 3968, -208),

    SCENE_AT_CUE(2, 70),
    SCENE_FOCUS_AT(88, -288, -382),
    SCENE_CAMERA_ANGLE(3664, 240, -208),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-60, -140, -420),
    SCENE_CAMERA_ANGLE(0, 288, -208),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 210, -195, -140, -420),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 210, 0, 288, -208),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(23, -288, -362),
    SCENE_CAMERA_ANGLE(3760, 272, -208),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-7, -80, 340),
    SCENE_CAMERA_ANGLE(2240, 4000, -240),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(-109, -106, 52),
    SCENE_CAMERA_ANGLE(150, 187, 284),

    SCENE_AT_CUE(7, 0),
    SCENE_FOCUS_AT(-28, -111, 239),
    SCENE_CAMERA_ANGLE(2221, 4036, -184),

    SCENE_AT_CUE(8, 0),
    SCENE_FOCUS_AT(23, -175, -213),
    SCENE_CAMERA_ANGLE(-555, 128, 25),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 200, -242, -178, -219),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 200, 528, 128, 0),

    SCENE_AT_PART(8, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-136, -96, -172),
    SCENE_CAMERA_ANGLE(2588, 128, 256),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part8Slot0Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part8Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part8Slot2Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part8Slot3Spawn),

    SCENE_AT_CUE(0, 211),
    SCENE_FOCUS_AT(-16, -113, 176),
    SCENE_CAMERA_ANGLE(4044, 40, 428),

    SCENE_AT_PART(9, 0),
    SCENE_FOCUS_AT(-163, -968, 3730),
    SCENE_CAMERA_ANGLE(3804, 3888, 736),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part8Slot0Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part8Slot1Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part8Slot2Spawn),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part8Slot3Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(80, -934, 2912),
    SCENE_CAMERA_ANGLE(1996, 3966, 704),

    SCENE_AT_CUE(1, 15),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part9Slot1Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part9Slot0Spawn),

    SCENE_AT_CUE(1, 60),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 130, 80, -1671, 2550),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 130, 1996, 3966, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(669, -2391, -202),
    SCENE_CAMERA_ANGLE(1616, 3806, 704),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part9Slot2Spawn),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(32, -2455, -342),
    SCENE_CAMERA_ANGLE(2204, 3886, 704),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(794, -2343, -388),
    SCENE_CAMERA_ANGLE(1596, 3998, 704),
    SCENE_REMOVE(g_sulphurBottomDeckEvent59Part9Slot2Spawn),
    SCENE_SPAWN(g_sulphurBottomDeckEvent59Part9Slot3Spawn),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-8347, -2392, -4420),
    SCENE_CAMERA_ANGLE(2684, 416, 896),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(-12467, 4296, -5097),
    SCENE_CAMERA_ANGLE(2284, 272, 688),
    SCENE_END,
};
