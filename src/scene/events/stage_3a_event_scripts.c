#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

extern EntitySpawn g_stage3AEventPart1SulphurBottomShip[];
extern EntitySpawn g_stage3AEventPart1ForbiddenIslandStorm[];
extern EntitySpawn g_stage3AEventPart1Bluecher[];

/* Entities the camera script spawns. */
/* 0x800F595C */
EntitySpawn g_stage3AEventPart0Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x27, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1024, -1024, 2048 },
};

/* clang-format off */
/* 0x800F5970 */
EntitySpawn g_stage3AEventPart0Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, -384, -1200, -1024, 2048 },
};

/* 0x800F5984 */
EntitySpawn g_stage3AEventPart0Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 1, 0, { 1, 0, 0, 0 }, 384, -768, -1280, 2048 },
};

/* 0x800F5998 */
EntitySpawn g_stage3AEventPart0Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 2, 0, { 0, 0, 0, 0 }, 256, -1280, -1344, 2048 },
};
/* clang-format on */

/* 0x800F59AC */
EntitySpawn g_stage3AEventPart0Slot4Spawn[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x12, 0, 5, 0, { 1, 0, 0, 3 }, 0, 0, 0, 0 },
};

/* 0x800F59C0 */
EntitySpawn g_stage3AEventPart0Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 2048 },
};

/* 0x800F59D4 */
EntitySpawn g_stage3AEventPart0Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, -160, -256, 1660, 2048 },
};

/* 0x800F59E8 */
EntitySpawn g_stage3AEventPart0Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 256, 0, 792, 1856 },
};

/* 0x800F59FC */
EntitySpawn g_stage3AEventPart0Slot8Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x21, 0, 0, 0, { 0, 0, 0, 0 }, -144, 0, 456, 2048 },
};

/* 0x800F5A10 */
EntitySpawn g_stage3AEventPart0Slot9Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, -32, 0, 440, 1880 },
};

/* 0x800F5A24 */
EntitySpawn g_stage3AEventPart0Slot10Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x00, 0x27, 0, 1, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 2048 },
};

/* clang-format off */
/* 0x800F5A38 */
EntitySpawn g_stage3AEventPart0Slot11Spawn[1] = {
    { ENTITY_ACTIVE, 11, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 960, 128, 0 },
};

/* 0x800F5A4C */
EntitySpawn g_stage3AEventPart0Slot12Spawn[1] = {
    { ENTITY_ACTIVE, 12, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 3, 0, { 1, 0, 0, 3 }, -1472, 0, 0, 0 },
};
/* clang-format on */

/* 0x800F5A60 */
EntitySpawn g_stage3AEventPart0Slot13Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x40, 0x3F, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 2048 },
};

/* 0x800F5A74 */
EntitySpawn g_stage3AEventPart0Slot14Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_ACTOR, 0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 2048 },
};

/* 0x800F5A88 */
EntitySpawn g_stage3AEventPart0Slot15Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_ACTOR, 0x00, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, -160, -256, 1660, 2048 },
};

/* 0x800F5A9C */
EntitySpawn g_stage3AEventPart0Slot16Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_ACTOR, 0x00, 0x28, 0, 1, 0, { 0, 0, 0, 0 }, 80, 0, -408, 2048 },
};

/* 0x800F5AB0 */
EntitySpawn g_stage3AEventPart0Slot17Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_ACTOR, 0x00, 0x21, 0, 1, 0, { 0, 0, 0, 0 }, -32, 0, -440, 2048 },
};

/* clang-format off */
/* 0x800F5AC4 */
EntitySpawn g_stage3AEventPart0Slot18Spawn[1] = {
    { ENTITY_ACTIVE, 18, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 1664, 3840, 0 },
};

/* 0x800F5AD8 */
EntitySpawn g_stage3AEventPart0Slot19Spawn[1] = {
    { ENTITY_ACTIVE, 19, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 3, 0, { 1, 0, 0, 3 }, 0, 1644, 3840, 0 },
};

/* 0x800F5AEC */
EntitySpawn g_stage3AEventPart1Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x27, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};

/* 0x800F5B00 */
EntitySpawn g_stage3AEventPart1Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 2048, 1792, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F5B14 */
EntitySpawn g_stage3AEventPart1Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 3, 0, { 1, 0, 0, 3 }, 0, 0, 128, 0 },
};
/* clang-format on */

/* 0x800F5B28 */
EntitySpawn g_stage3AEventPart1Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x3F, 0, 1, 0, { 0, 0, 0, 0 }, 0, -6144, -4096, 2048 },
};

/* 0x800F5B78 */
EntitySpawn g_stage3AEventPart1Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x3F, 0, 2, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 2048 },
};

/* 0x800F5B8C */
EntitySpawn g_stage3AEventPart1Slot8Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x74, 0, 0, 0, { 0, 0, 0, 0 }, 512, -512, 5120, 0 },
};

/* clang-format off */
/* 0x800F5BA0 */
EntitySpawn g_stage3AEventPart1Slot9Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 9, SPAWN_ACTOR, 0x00, 0x27, 0, 4, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};

/* 0x800F5BB4 */
EntitySpawn g_stage3AEventPart1Slot10Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x46, 0, 0, 0, { 0, 0, 0, 0 }, 768, 320, -1024, 0 },
};

/* 0x800F5BC8 */
EntitySpawn g_stage3AEventPart1Slot11Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x46, 0, 0, 0, { 1, 0, 0, 0 }, -768, 320, -1024, 0 },
};
/* clang-format on */

/* 0x800F5BF0 */
EntitySpawn g_stage3AEventPart1Slot13Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x00, 0x74, 0, 1, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 0 },
};

/* clang-format off */
/* 0x800F5C04 */
EntitySpawn g_stage3AEventPart1Slot14Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 14, SPAWN_ACTOR, 0x00, 0x27, 0, 5, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};
/* clang-format on */

/* 0x800F5C18 */
EntitySpawn g_stage3AEventPart1Slot15Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_ACTOR, 0x00, 0x16, 0, 3, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 2048 },
};

/* 0x800F5C2C */
EntitySpawn g_stage3AEventPart1Slot16Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_ACTOR, 0x00, 0x1A, 0, 2, 0, { 0, 0, 0, 0 }, -160, -256, 1660, 2048 },
};

/* clang-format off */
/* 0x800F5C40 */
EntitySpawn g_stage3AEventPart1Slot17Spawn[1] = {
    { ENTITY_ACTIVE, 17, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 1960, 4800, 0 },
};

/* 0x800F5C54 */
EntitySpawn g_stage3AEventPart1Slot18Spawn[1] = {
    { ENTITY_ACTIVE, 18, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 3, 0, { 1, 0, 0, 3 }, 0, 0, 3840, 0 },
};
/* clang-format on */

/* 0x800F5C68 */
EntitySpawn g_stage3AEventPart1Slot19Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 19, SPAWN_ACTOR, 0x00, 0x3F, 0, 4, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 0 },
};

/* clang-format off */
/* 0x800F5C7C */
EntitySpawn g_stage3AEventPart1Slot20Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 20, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1600, 4096, 32 },
};

/* 0x800F5C90 */
EntitySpawn g_stage3AEventPart1Slot21Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 21, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x06, 0, 0, 0, { 1, 0, 0, 0 }, -1856, -1984, 3520, 3776 },
};

/* 0x800F5CA4 */
EntitySpawn g_stage3AEventPart1Slot22Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 22, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x06, 0, 0, 0, { 2, 0, 0, 0 }, 1024, -1728, 4160, 192 },
};

/* 0x800F5CB8 */
EntitySpawn g_stage3AEventPart1Slot23Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 23, SPAWN_ACTOR, 0x00, 0x27, 0, 6, 0, { 0, 0, 0, 0 }, 0, -768, -512, 2048 },
};

/* 0x800F5CCC */
EntitySpawn g_stage3AEventPart1Slot24Spawn[1] = {
    { ENTITY_ACTIVE, 24, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 960, 128, 0 },
};

/* 0x800F5CE0 */
EntitySpawn g_stage3AEventPart1Slot25Spawn[1] = {
    { ENTITY_ACTIVE, 25, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 3, 0, { 1, 0, 0, 3 }, -1800, 0, 0, 0 },
};
/* clang-format on */

/* 0x800F5CF4 */
EntitySpawn g_stage3AEventPart1Slot26Spawn[1] = {
    { ENTITY_ACTIVE, 26, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x12, 0, 5, 0, { 1, 0, 0, 3 }, 0, 0, 0, 0 },
};

/* 0x800F5D08 */
EntitySpawn g_stage3AEventPart2Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x39, 0, 0, 0, { 0, 0, 0, 0 }, -160, 0, -232, 0 },
};

/* 0x800F5D1C */
SceneWord g_stage3AEventCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage3AEventPart0Slot0Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot1Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot2Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot3Spawn),
    SCENE_FOCUS_AT(0, -1024, 0),
    SCENE_CAMERA_ANGLE(3840, 352, 2008),

    SCENE_AT_CUE(0, 385),
    SCENE_SPAWN(g_stage3AEventPart0Slot4Spawn),
    SCENE_FOCUS_ON_ENTITY(0, 100, 0, 0),
    SCENE_CAMERA_ANGLE(2048, 4064, 1560),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 520, 0, 0, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 520, 2000, 4064, 1560),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage3AEventPart0Slot0Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot1Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot2Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot3Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot4Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot5Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot6Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot7Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot8Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot9Spawn),
    SCENE_FOCUS_AT(-72, -188, 1056),
    SCENE_CAMERA_ANGLE(784, 578, 1860),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 40),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(40, -364, 1536),
    SCENE_CAMERA_ANGLE(2160, 288, 480),

    SCENE_AT_CUE(1, 310),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(8, 40, -184, 0),
    SCENE_CAMERA_ANGLE(1856, 16, 224),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(5, -60, -176, -48),
    SCENE_CAMERA_ANGLE(1592, 4000, 280),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(5, 0, -180, 0),
    SCENE_CAMERA_ANGLE(2048, 0, 140),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart0Slot5Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot6Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot7Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot8Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot9Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot4Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot10Spawn),
    SCENE_FOCUS_AT(0, -1024, -320),
    SCENE_CAMERA_ANGLE(512, -64, 1800),

    SCENE_AT_CUE(4, 90),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart0Slot4Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot11Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot12Spawn),
    SCENE_FOCUS_AT(0, -1024, -512),
    SCENE_CAMERA_ANGLE(700, 100, 4000),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart0Slot10Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot11Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot12Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot13Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot4Spawn),
    SCENE_FOCUS_AT(0, -1160, 0),
    SCENE_CAMERA_ANGLE(1536, 160, 1100),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(0, -1228, 0),
    SCENE_CAMERA_ANGLE(1408, -32, 236),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-128, -1024, 0),
    SCENE_CAMERA_ANGLE(2000, 128, 1024),

    SCENE_AT_CUE(8, 0),
    SCENE_REMOVE(g_stage3AEventPart0Slot13Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot4Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot14Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot15Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot18Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot19Spawn),
    SCENE_FOCUS_AT(0, -416, 1860),
    SCENE_CAMERA_ANGLE(208, 160, 2048),

    SCENE_AT_CUE(9, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage3AEventPart0Slot18Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot19Spawn),
    SCENE_SPAWN(g_stage3AEventPart0Slot16Spawn),
    SCENE_FOCUS_ON_ENTITY(16, 0, -152, 0),
    SCENE_CAMERA_ANGLE(1892, 64, 115),

    SCENE_AT_CUE(10, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage3AEventPart0Slot17Spawn),
    SCENE_FOCUS_ON_ENTITY(14, -36, -148, -48),
    SCENE_CAMERA_ANGLE(1640, 48, 304),

    SCENE_AT_CUE(11, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage3AEventPart0Slot14Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot15Spawn),
    SCENE_FOCUS_ON_ENTITY(16, -32, -172, 0),
    SCENE_CAMERA_ANGLE(2444, 0, 160),

    SCENE_AT_PART(1, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart0Slot16Spawn),
    SCENE_REMOVE(g_stage3AEventPart0Slot17Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot0Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot1Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot2Spawn),
    SCENE_FOCUS_AT(160, -128, 0),
    SCENE_CAMERA_ANGLE(0, 64, 2048),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage3AEventPart1Slot0Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot1Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot2Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot3Spawn),
    SCENE_FOCUS_AT(0, -2228, 0),
    SCENE_CAMERA_ANGLE(1952, 3660, 440),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_stage3AEventPart1SulphurBottomShip),
    SCENE_SPAWN(g_stage3AEventPart1ForbiddenIslandStorm),
    SCENE_FOCUS_AT(0, -2048, 2048),
    SCENE_CAMERA_ANGLE(2304, 448, 1280),

    SCENE_AT_CUE(2, 16),
    SCENE_REMOVE(g_stage3AEventPart1SulphurBottomShip),
    SCENE_REMOVE(g_stage3AEventPart1ForbiddenIslandStorm),
    SCENE_FOCUS_AT(0, -2048, 0),
    SCENE_CAMERA_ANGLE(3500, 4000, 1648),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage3AEventPart1Slot3Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Bluecher),
    SCENE_FOCUS_ON_ENTITY(6, 0, -176, 0),
    SCENE_CAMERA_ANGLE(1648, 4064, 192),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart1Bluecher),
    SCENE_SPAWN(g_stage3AEventPart1Slot7Spawn),
    SCENE_FOCUS_AT(0, -2048, -992),
    SCENE_CAMERA_ANGLE(1784, 3696, 2048),

    SCENE_AT_CUE(5, 0),
    SCENE_REMOVE(g_stage3AEventPart1Slot7Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot8Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot9Spawn),
    SCENE_FOCUS_AT(0, 0, 4096),
    SCENE_CAMERA_ANGLE(3648, 416, 5120),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 64, 0, 0, 2048),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 64, 3648, 416, 5120),

    SCENE_AT_CUE(5, 64),
    SCENE_SPAWN(g_stage3AEventPart1Slot26Spawn),
    SCENE_FOCUS_ON_ENTITY(8, 0, -32, 0),
    SCENE_CAMERA_ANGLE(2180, 64, 512),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 32, 2180, 128, 320),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart1Slot8Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot9Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot10Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot11Spawn),
    SCENE_FOCUS_AT(768, -128, -1024),
    SCENE_CAMERA_ANGLE(2192, 0, 2048),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(6, 20),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(12, 52, -208, 0),
    SCENE_CAMERA_ANGLE(0, 0, 164),

    SCENE_AT_CUE(6, 35),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(1024, -256, -320),
    SCENE_CAMERA_ANGLE(2736, 288, 2048),

    SCENE_AT_CUE(7, 0),
    SCENE_REMOVE(g_stage3AEventPart1Slot10Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot11Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot26Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot13Spawn),
    SCENE_FOCUS_AT(0, -1088, -44),
    SCENE_CAMERA_ANGLE(3072, 0, 384),

    SCENE_AT_CUE(8, 0),
    SCENE_REMOVE(g_stage3AEventPart1Slot26Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot14Spawn),
    SCENE_FOCUS_AT(80, -448, -3072),
    SCENE_CAMERA_ANGLE(3936, 3776, 4608),

    SCENE_AT_CUE(9, 0),
    SCENE_REMOVE(g_stage3AEventPart1Slot13Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot14Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot15Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot16Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot17Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot18Spawn),
    SCENE_FOCUS_ON_ENTITY(15, 0, -128, 0),
    SCENE_CAMERA_ANGLE(0, 128, 640),

    SCENE_AT_CUE(10, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage3AEventPart1Slot15Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot16Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot17Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot18Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot26Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot19Spawn),
    SCENE_FOCUS_AT(-24, -1216, -28),
    SCENE_CAMERA_ANGLE(3252, 48, 248),

    SCENE_AT_CUE(10, 160),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_stage3AEventPart1Slot20Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot21Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot22Spawn),
    SCENE_FOCUS_AT(64, -1152, 0),
    SCENE_CAMERA_ANGLE(4032, -96, 1200),

    SCENE_AT_CUE(10, 260),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage3AEventPart1Slot20Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot21Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot22Spawn),
    SCENE_FOCUS_AT(52, -1152, -120),
    SCENE_CAMERA_ANGLE(3888, 4060, 364),

    SCENE_AT_CUE(11, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage3AEventPart1Slot19Spawn),
    SCENE_REMOVE(g_stage3AEventPart1Slot26Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot23Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot24Spawn),
    SCENE_SPAWN(g_stage3AEventPart1Slot25Spawn),
    SCENE_FOCUS_AT(0, -1024, 0),
    SCENE_CAMERA_ANGLE(1400, 84, 4432),

    SCENE_AT_PART(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage3AEventPart2Slot0Spawn),
    SCENE_FOCUS_AT(-240, -132, -272),
    SCENE_CAMERA_ANGLE(3568, -64, 128),

    SCENE_AT_CUE(0, 210),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -188, -140, -272),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 3568, -80, 160),
    SCENE_END,
};
