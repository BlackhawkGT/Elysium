#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* clang-format off */
/* 0x800F1544 */
EntitySpawn g_stage02EventPart0Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x27, 0, 0, 0, { 0, 0, 0, 0 }, 0, -2000, 1936, 65408 },
};

/* 0x800F1558 */
EntitySpawn g_stage02EventPart0Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, 300, -1850, 1600, 0 },
};

/* 0x800F156C */
EntitySpawn g_stage02EventPart0Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 100, -2250, 1800, 0 },
};

/* 0x800F1580 */
EntitySpawn g_stage02EventPart0Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 280, -1800, 300, 0 },
};

/* 0x800F1594 */
EntitySpawn g_stage02EventPart0Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, 400, -1850, -400, 0 },
};
/* clang-format on */

/* 0x800F15A8 */
EntitySpawn g_stage02EventPart0Slot5Spawn[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 5, 0, { 1, 0, 0, 1 }, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800F15BC */
EntitySpawn g_stage02EventPart1Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 45, -1, 340, 2048 },
};

/* 0x800F15D0 */
EntitySpawn g_stage02EventPart1Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, -45, -1, -38, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F15E4 */
EntitySpawn g_stage02EventPart1Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x14, 0, 0, 0, { 0, 0, 0, 0 }, -50, 0, 0, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F15F8 */
EntitySpawn g_stage02EventPart1Slot3Spawn[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 2, 0, { 0, 0, 0, 0 }, -24, 3120, 5848, 0 },
};

/* 0x800F160C */
EntitySpawn g_stage02EventPart1Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x14, 0, 1, 0, { 0, 0, 216, 14 }, 21, -105, 452, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1620 */
EntitySpawn g_stage02EventPart1Slot5Spawn[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 3, 0, { 0, 0, 0, 1 }, 0, 0, 5000, 0 },
};
/* clang-format on */

/* 0x800F1634 */
EntitySpawn g_stage02EventPart1Slot6Spawn[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 6, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800F1648 */
EntitySpawn g_stage02EventPart1Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x14, 0, 1, 0, { 0, 0, 56, 14 }, 31, -104, 406, 3872 },
};
/* clang-format on */

/* 0x800F165C */
EntitySpawn g_stage02EventPart2Cue2Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 1, 0, 0, 0 }, 73, -128, 1724, 0 },
};

/* 0x800F1670 */
EntitySpawn g_stage02EventPart2Cue1Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 1, 0, 0, 0 }, 4460, -1, -984, 2048 },
};

/* 0x800F1684 */
EntitySpawn g_stage02EventPart2Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 1, 0, 0, 0 }, 0, -1, 1696, 0 },
};

/* 0x800F1698 */
EntitySpawn g_stage02EventPart2Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, -235, -1, -512, 3641 },
};

/* 0x800F16AC */
EntitySpawn g_stage02EventPart2Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 1, 0, 0, 0 }, 253, -1, 32, 1024 },
};

/* 0x800F16C0 */
EntitySpawn g_stage02EventPart2Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 2, 0, 0, 0 }, 4560, -1, -1066, 2048 },
};

/* 0x800F16D4 */
EntitySpawn g_stage02EventPart2Cue2Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 3, 0, 0, 0 }, 640, -1, 1712, 120 },
};

/* 0x800F16E8 */
EntitySpawn g_stage02EventPart2Cue2Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 3, 0, 0, 0 }, -640, -1, 1712, 3976 },
};

/* 0x800F16FC */
EntitySpawn g_stage02EventPart2Cue2Slot8Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x25, 0, 0, 0, { 0, 0, 0, 0 }, -300, -1, 100, 2100 },
};

/* 0x800F1710 */
EntitySpawn g_stage02EventPart2Cue2Slot9Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x23, 0, 0, 0, { 0, 0, 0, 0 }, -260, -1, 190, 344 },
};

/* clang-format off */
/* 0x800F1724 */
EntitySpawn g_stage02EventPart2Cue6Slot10Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x16, 0, 8, 0, { 0, 0, 0, 0 }, 42, -1, -100, 2048 },
};

/* 0x800F1738 */
EntitySpawn g_stage02EventPart2Cue6Slot11Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x16, 0, 9, 0, { 0, 0, 0, 0 }, 0, -1, -143, 2048 },
};

/* 0x800F174C */
EntitySpawn g_stage02EventPart2Cue6Slot12Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x16, 0, 10, 0, { 0, 0, 0, 0 }, -50, -1, -100, 2048 },
};

/* 0x800F1760 */
EntitySpawn g_stage02EventPart2Cue6Slot13Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x16, 0, 11, 0, { 0, 0, 0, 0 }, 42, -1, -250, 2048 },
};

/* 0x800F1774 */
EntitySpawn g_stage02EventPart2Slot14Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -62, -350, 1550, 3656 },
};

/* 0x800F1788 */
EntitySpawn g_stage02EventPart2Slot15Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -34, -350, 1518, 3352 },
};

/* 0x800F179C */
EntitySpawn g_stage02EventPart2Slot16Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 42, -350, 1542, 2440 },
};
/* clang-format on */

/* 0x800F17B0 */
EntitySpawn g_stage02EventPart2Cue12Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 1, 0, 0, 0 }, 160, -128, 1708, 0 },
};

/* clang-format off */
/* 0x800F17C4 */
EntitySpawn g_stage02EventPart2Cue12Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 1, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 1, 0, 0, 0 }, 0, -128, 1654, 0 },
};
/* clang-format on */

/* 0x800F17D8 */
EntitySpawn g_stage02BonneSpawns[4] = {
    /* Glyde */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x1E, 0, 0, 0, { 0, 0, 0, 0 }, -50, -1, -100, 2048 },
    /* Teisel */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x21, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -143, 2048 },
    /* Tron */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, 42, -1, -100, 2048 },
    /* Klaymoor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x3C, 0, 0, 0, { 0, 0, 0, 0 }, 42, -1, -250, 2048 },
};

/* 0x800F1828 */
EntitySpawn g_stage02EventPart2Cue8Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 3, 0, 0, 0 }, -944, -1, -1680, 2048 },
};

/* 0x800F183C */
EntitySpawn g_stage02EventPart2Cue8Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 3, 0, 0, 0 }, -2584, -1, -1800, 2048 },
};

/* 0x800F1850 */
EntitySpawn g_stage02EventPart2Cue12Slot8Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 3, 0, 0, 0 }, 640, -1, 1712, 120 },
};

/* 0x800F1864 */
EntitySpawn g_stage02EventPart2Cue12Slot9Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 3, 0, 0, 0 }, -640, -1, 1712, 3976 },
};

/* clang-format off */
/* 0x800F1878 */
EntitySpawn g_stage02EventPart2Cue14Slot10Spawn[1] = {
    { ENTITY_ACTIVE, 10, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 4, 0, { 0, 0, 2, 1 }, 0, 0, 3300, 0 },
};

/* 0x800F188C */
EntitySpawn g_stage02EventPart2Cue14Slot11Spawn[1] = {
    { ENTITY_ACTIVE, 11, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x12, 0, 0, 0, { 0, 0, 0, 0 }, 1400, 400, 5200, 0 },
};
/* clang-format on */

/* 0x800F18A0 */
EntitySpawn g_stage02EventPart2Cue14Slot12Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x09, 0, 0, 0, { 0, 4, 0, 0 }, 0, -1, 0, 0 },
};

/* clang-format off */
/* 0x800F18B4 */
EntitySpawn g_stage02EventPart2Cue14Slot13Spawn[1] = {
    { ENTITY_ACTIVE, 13, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x15, 0, 1, 0, { 0, 7, 0, 0 }, 1300, 400, 3600, 0 },
};
/* clang-format on */

/* 0x800F18C8 */
SceneWord g_stage02EventCameraScript[] = {
    SCENE_AT_FRAME(0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage02EventPart0Slot0Spawn),
    SCENE_SPAWN(g_stage02EventPart0Slot1Spawn),
    SCENE_SPAWN(g_stage02EventPart0Slot2Spawn),
    SCENE_SPAWN(g_stage02EventPart0Slot3Spawn),
    SCENE_SPAWN(g_stage02EventPart0Slot4Spawn),
    SCENE_SPAWN(g_stage02EventPart0Slot5Spawn),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(0, -360, 96, 0),
    SCENE_CAMERA_AT(754, -1876, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_STAYS,
    SCENE_REMOVE(g_stage02EventPart0Slot5Spawn),
    SCENE_FOCUS_AT(208, -1350, 526),
    SCENE_CAMERA_ANGLE(3864, 3509, 0),

    SCENE_AT_PART(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage02EventPart1Slot0Spawn),
    SCENE_SPAWN(g_stage02EventPart1Slot7Spawn),
    SCENE_SPAWN(g_stage02EventPart1Slot6Spawn),
    SCENE_FOCUS_AT(174, -90, 668),
    SCENE_CAMERA_ANGLE(2386, 3945, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage02EventPart1Slot6Spawn),
    SCENE_SPAWN(g_stage02EventPart1Slot5Spawn),
    SCENE_SPAWN(g_stage02EventPart1Slot1Spawn),
    SCENE_FOCUS_AT(156, -152, 226),
    SCENE_CAMERA_ANGLE(3591, 4044, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_stage02EventPart1Slot5Spawn),
    SCENE_FOCUS_AT(98, -135, 526),
    SCENE_CAMERA_ANGLE(2369, 4016, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_stage02EventPart1Slot2Spawn),
    SCENE_FOCUS_AT(23, -73, 3),
    SCENE_CAMERA_ANGLE(3091, 352, 0),

    SCENE_AT_CUE(3, 5),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 46, 3091, 200, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_REMOVE(g_stage02EventPart1Slot2Spawn),
    SCENE_FOCUS_AT(98, -135, 526),
    SCENE_CAMERA_ANGLE(2369, 4016, 0),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage02EventPart1Slot3Spawn),
    SCENE_SPAWN(g_stage02EventPart1Slot5Spawn),
    SCENE_FOCUS_AT(-5, -180, 179),
    SCENE_CAMERA_ANGLE(0, 121, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 54, -5, -230, 179),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(2346, 1301, 2958),
    SCENE_CAMERA_ANGLE(3648, 121, 0),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage02EventPart1Slot3Spawn),
    SCENE_REMOVE(g_stage02EventPart1Slot5Spawn),
    SCENE_FOCUS_AT(120, -137, 518),
    SCENE_CAMERA_ANGLE(2441, 4117, 0),

    SCENE_AT_CUE(7, 150),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, 108, -137, 507),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 2466, 4025, 0),

    SCENE_AT_CUE(8, 40),
    SCENE_REMOVE(g_stage02EventPart1Slot7Spawn),
    SCENE_FOCUS_AT(-17, -159, 558),
    SCENE_CAMERA_ANGLE(1963, 62, 0),

    SCENE_AT_CUE(9, 0),
    SCENE_FOCUS_AT(85, -174, -59),
    SCENE_CAMERA_ANGLE(2887, 4068, 0),

    SCENE_AT_CUE(10, 0),
    SCENE_SPAWN(g_stage02EventPart1Slot5Spawn),

    SCENE_AT_CUE(10, 20),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_SPAWN(g_stage02EventPart1Slot4Spawn),
    SCENE_FOCUS_ON_ENTITY(0, -40, -150, 0),
    SCENE_CAMERA_ANGLE(2393, 4035, 208),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 95, 0, -182, 52),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 95, 3833, 4355, 216),

    SCENE_AT_CUE(11, 0),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(110, -123, 511),
    SCENE_CAMERA_ANGLE(2369, 4011, 0),

    SCENE_AT_CUE(12, 0),
    SCENE_FOCUS_AT(121, -209, 255),
    SCENE_CAMERA_ANGLE(3825, 187, 0),

    SCENE_AT_CUE(13, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(60, -182, 308),
    SCENE_CAMERA_ANGLE(3943, 200, -90),

    SCENE_AT_PART(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage02EventPart2Slot3Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot4Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot14Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot15Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot16Spawn),
    SCENE_FOCUS_AT(-160, -169, -760),
    SCENE_CAMERA_ANGLE(14, 4020, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage02EventPart2Slot3Spawn),
    SCENE_REMOVE(g_stage02EventPart2Slot4Spawn),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_SPAWN(g_stage02EventPart2Cue1Slot1Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot5Spawn),
    SCENE_FOCUS_ON_ENTITY(1, 0, -185, 0),
    SCENE_CAMERA_ANGLE(1536, 4100, 156),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_stage02EventPart2Cue1Slot1Spawn),
    SCENE_REMOVE(g_stage02EventPart2Slot5Spawn),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_STAYS,
    SCENE_SPAWN(g_stage02EventPart2Cue2Slot0Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot2Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue2Slot6Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue2Slot7Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue2Slot8Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue2Slot9Spawn),
    SCENE_FOCUS_AT(-423, -170, 85),
    SCENE_CAMERA_ANGLE(790, 4115, 0),

    SCENE_AT_CUE(2, 130),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 310, 4040, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage02EventPart2Cue2Slot8Spawn),
    SCENE_REMOVE(g_stage02EventPart2Cue2Slot9Spawn),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(118, -400, 1530),
    SCENE_CAMERA_ANGLE(3832, 3987, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(0, -252, 141),
    SCENE_CAMERA_ANGLE(0, 4139, 64),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 40, 0, -272, 141),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 40, 0, 4060, 64),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-66, -425, 1502),
    SCENE_CAMERA_ANGLE(312, 4062, 0),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage02EventPart2Cue2Slot0Spawn),
    SCENE_REMOVE(g_stage02EventPart2Slot2Spawn),
    SCENE_REMOVE(g_stage02EventPart2Cue2Slot6Spawn),
    SCENE_REMOVE(g_stage02EventPart2Cue2Slot7Spawn),
    SCENE_REMOVE(g_stage02EventPart2Slot14Spawn),
    SCENE_REMOVE(g_stage02EventPart2Slot15Spawn),
    SCENE_REMOVE(g_stage02EventPart2Slot16Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue6Slot12Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue6Slot11Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue6Slot10Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue6Slot13Spawn),
    SCENE_FOCUS_AT(0, -428, 1616),
    SCENE_CAMERA_ANGLE(2048, 197, 0),

    SCENE_AT_CUE(7, 0),
    SCENE_FOCUS_AT(-4, -205, 68),
    SCENE_CAMERA_ANGLE(2048, 102, 0),

    SCENE_AT_CUE(8, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage02EventPart2Cue8Slot6Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue8Slot7Spawn),
    SCENE_FOCUS_AT(43, -198, -15),
    SCENE_CAMERA_ANGLE(2448, 85, 0),

    SCENE_AT_CUE(9, 0),
    SCENE_FOCUS_AT(-22, -218, -20),
    SCENE_CAMERA_ANGLE(1746, 4347, 0),

    SCENE_AT_CUE(9, 170),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 20, 1854, 3987, 0),

    SCENE_AT_CUE(10, 0),
    SCENE_FOCUS_AT(17, -169, 88),
    SCENE_CAMERA_ANGLE(2098, 4095, 0),

    SCENE_AT_CUE(11, 0),
    SCENE_REMOVE(&g_stage02BonneSpawns[0]),
    SCENE_REMOVE(&g_stage02BonneSpawns[1]),
    SCENE_REMOVE(&g_stage02BonneSpawns[2]),
    SCENE_REMOVE(&g_stage02BonneSpawns[3]),
    SCENE_REMOVE(g_stage02EventPart2Cue8Slot6Spawn),
    SCENE_REMOVE(g_stage02EventPart2Cue8Slot7Spawn),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(34, -972, 1468),
    SCENE_CAMERA_ANGLE(4071, 3907, 0),

    SCENE_AT_CUE(12, 0),
    SCENE_SPAWN(g_stage02EventPart2Cue12Slot0Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue12Slot1Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue12Slot8Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue12Slot9Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot14Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot15Spawn),
    SCENE_SPAWN(g_stage02EventPart2Slot16Spawn),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 45, -429, 1512),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 3889, 4079, 0),

    SCENE_AT_CUE(12, 265),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 20, 45, -407, 1512),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 20, 4433, 4152, 0),

    SCENE_AT_CUE(12, 331),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -48, -440, 1434),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 4217, 4108, 0),

    SCENE_AT_CUE(13, 0),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(1, -48, -184, -220),
    SCENE_CAMERA_ANGLE(121, 4108, 0),

    SCENE_AT_CUE(13, 120),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, -12, -167, -350),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, 0, 4061, 0),

    SCENE_AT_CUE(14, 0),
    SCENE_SPAWN(g_stage02EventPart2Cue14Slot10Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue14Slot11Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue14Slot12Spawn),
    SCENE_SPAWN(g_stage02EventPart2Cue14Slot13Spawn),

    SCENE_AT_CUE(14, 117),
    SCENE_FOCUS_STAYS,
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, -9, -322, -529),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 3, 4060, 0),
    SCENE_END,
};
