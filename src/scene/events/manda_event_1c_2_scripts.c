#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "scene_script.h"
#include "scene_timeline_blocks.h"
#include "player.h"

extern EntitySpawn g_stage46Event3CGuildmaster[];

/* 0x800F24A8 */
SceneWord g_stage46Event3CCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage46Event3CGuildmaster),
    SCENE_FOCUS_ON_ENTITY(0, -600, 96, 6),
    SCENE_CAMERA_ANGLE(3078, 258, 944),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_FRAME(20),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 8, -746, 160, 6),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 8, 3078, 258, 944),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_ON_ENTITY(0, -108, -230, 464),
    SCENE_CAMERA_ANGLE(3910, 4000, 752),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(462, 200, 222),
    SCENE_CAMERA_ANGLE(678, 336, 752),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-998, -2616, -2268),
    SCENE_CAMERA_ANGLE(262, 3808, 816),
    SCENE_END,
};

extern EntitySpawn g_ninoEvent3DStageEntities[];

/* Entities the camera script spawns. */
/* clang-format off */
/* 0x801080F8 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3DSlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x21, 0, 1, 0, { 0, 0, 0, 0 }, 256, -2368, -4608, 2048 },
};
/* clang-format on */

/* 0x801081C0 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
SceneWord g_ninoEvent3DCameraScript[37] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent3DSlot0Spawn),
    SCENE_SPAWN(g_ninoEvent3DStageEntities),
    SCENE_SPAWN(&g_ninoEvent3DStageEntities[1]),
    SCENE_SPAWN(&g_ninoEvent3DStageEntities[2]),
    SCENE_SPAWN(&g_ninoEvent3DStageEntities[3]),
    SCENE_FOCUS_AT(-62, -2560, -5372),
    SCENE_CAMERA_ANGLE(134, 112, 896),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(28, -2272, -2388),
    SCENE_CAMERA_ANGLE(1686, 112, 896),
    SCENE_END,
};

/* 0x800F21C8 */
EntitySpawn g_stage46Event31Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -4096, -2048, 4096, 0 },
};

/* 0x800F21DC */
EntitySpawn g_stage46Event31Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x30, 0, 1, 0, { 0, 0, 0, 0 }, -1024, -6656, 8192, 0 },
};

/* 0x800F21F0 */
EntitySpawn g_stage46Event31Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -216, 0 },
};

/* 0x800F2204 */
EntitySpawn g_stage46Event31Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 64, 0, -64, 1024 },
};

/* 0x800F2218 */
EntitySpawn g_stage46Event31Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x30, 0, 2, 0, { 0, 0, 0, 0 }, 768, -7168, 8192, 1536 },
};

/* 0x800F222C */
SceneWord g_stage46Event31CameraScript[129] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage46Event31Slot1Spawn),
    SCENE_FOCUS_ON_ENTITY(1, 1348, -1386, -3240),
    SCENE_CAMERA_ANGLE(-170, 293, 863),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 150, -890, -1290, -2194),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 150, 162, 293, 863),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_stage46Event31Slot2Spawn),
    SCENE_FOCUS_AT(807, -2051, -908),
    SCENE_CAMERA_ANGLE(3814, 262, 704),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 150, 810, -3588, -912),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 150, 3814, -154, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage46Event31Slot3Spawn),
    SCENE_SPAWN(g_stage46Event31Slot4Spawn),
    SCENE_FOCUS_AT(-352, 225, 200),
    SCENE_CAMERA_ANGLE(3622, 280, 752),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 90, -352, 100, 200),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 90, 3622, 280, 752),

    SCENE_AT_CUE(2, 158),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 78, 200),

    SCENE_AT_CUE(2, 160),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 4, -352, 125, 200),

    SCENE_AT_CUE(2, 164),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 4, -352, 86, 200),

    SCENE_AT_CUE(2, 168),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 102, 200),

    SCENE_AT_CUE(2, 170),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 95, 200),

    SCENE_AT_CUE(2, 172),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 101, 200),

    SCENE_AT_CUE(2, 174),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 99, 200),

    SCENE_AT_CUE(2, 176),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 2, -352, 100, 200),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_stage46Event31Slot5Spawn),
    SCENE_FOCUS_AT(484, -3754, -664),
    SCENE_CAMERA_ANGLE(3942, -160, 752),

    SCENE_AT_CUE(3, 130),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 658, -3458, -838),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 3942, -160, 752),
    SCENE_END,
};

/* 0x800FA85C */
EntitySpawn g_calbaniaEvent24Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x71, 0, 1, 0, { 0, 0, 0, 0 }, -196, 0, 0, 1024 },
};

/* 0x800FA870 */
EntitySpawn g_calbaniaEvent24Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, 832, -64, 0, 3072 },
};

/* 0x800FA884 */
EntitySpawn g_calbaniaEvent24Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x71, 0, 2, 0, { 0, 0, 0, 0 }, -238, 0, 0, 2048 },
};

/* 0x800FA954 */
SceneWord g_calbaniaEvent24CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-743, -94, -249),
    SCENE_CAMERA_ANGLE(2764, 67, 700),
    SCENE_SPAWN(g_calbaniaEvent24Slot0Spawn),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(1204, -268, 93),
    SCENE_CAMERA_ANGLE(816, 3952, 704),
    SCENE_SPAWN(g_calbaniaEvent24Slot1Spawn),

    SCENE_AT_CUE(2, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-724, -59, -213),
    SCENE_CAMERA_ANGLE(2769, 99, 711),
    SCENE_SPAWN(g_calbaniaEvent24Slot2Spawn),

    SCENE_AT_CUE(3, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-12, -271, 176),
    SCENE_CAMERA_ANGLE(715, 3888, 696),

    SCENE_AT_CUE(4, 0),
    SCENE_END,
};

/* 0x800FC2CC in DAT/ST2502T.BIN and DAT/ST25T.BIN */
EntitySpawn g_mandaEvent1CSlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x09, 1, 0, 0, { 0, 0, 0, 0 }, 0, -224, 0, 0 },
};

/* clang-format off */
/* 0x800FC2E0 in DAT/ST2502T.BIN and DAT/ST25T.BIN */
EntitySpawn g_mandaEvent1CSlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, -724, -1792, 1101, 1040 },
};
/* clang-format on */

/* 0x800FC2F4 in DAT/ST2502T.BIN and DAT/ST25T.BIN */
SceneWord g_mandaEvent1CCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(0, 0, -512, 0),
    SCENE_CAMERA_AT(0, -844, -1472),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 56, 0, -384, 0),
    SCENE_GLIDE_CAMERA(GLIDE_SMOOTH, 56, 0, -436, -2304),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_mandaEvent1CSlot1Spawn),
    SCENE_FOCUS_AT(0, -544, 0),
    SCENE_CAMERA_AT(0, -436, -2304),

    SCENE_AT_CUE(1, 32),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 72, -1142, -356, -554),
    SCENE_GLIDE_CAMERA(GLIDE_SLOW_DOWN, 72, -344, -420, -1960),

    SCENE_AT_CUE(2, 0),
    SCENE_CAMERA_ORBITS,
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-883, -306, -1072),
    SCENE_CAMERA_ANGLE(1143, 176, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-1109, -436, -1185),
    SCENE_CAMERA_ANGLE(692, 223, 31),

    SCENE_AT_CUE(3, 371),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, -1676, -346, -686),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 1123, 134, 130),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-1488, -280, -698),
    SCENE_CAMERA_ANGLE(982, 683, 153),

    SCENE_AT_CUE(5, 0),
    SCENE_SPAWN(g_mandaEvent1CSlot2Spawn),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-1645, -411, -698),
    SCENE_CAMERA_ANGLE(325, 4011, 153),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-91, -687, 2),
    SCENE_CAMERA_ANGLE(3719, 80, 153),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 4, -143, 0),
    SCENE_CAMERA_ANGLE(3817, 28, 113),

    SCENE_AT_CUE(8, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(0, -143, 0),
    SCENE_CAMERA_ANGLE(1243, 63, 320),

    SCENE_AT_CUE(9, 0),
    SCENE_REMOVE(g_mandaEvent1CSlot1Spawn),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(-443, -666, 711),
    SCENE_CAMERA_ANGLE(3670, 111, 1100),

    SCENE_AT_CUE(10, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(84, -191, 0),
    SCENE_CAMERA_ANGLE(3955, 3807, 340),

    SCENE_AT_CUE(10, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, -40, -191, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 3800, 3807, 340),

    SCENE_AT_CUE(11, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(-892, -372, -1052),
    SCENE_CAMERA_ANGLE(1146, 561, 135),
    SCENE_END,
};

/* clang-format off */
/* 0x801019A8 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 0, 1, 0, { 0, 0, 0, 0 }, 4224, -3840, 0, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x801019BC in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 0, 0, 0, { 0, 0, 0, 0 }, 4480, -3712, 0, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x801019D0 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 0, 0, 0, { 0, 0, 0, 0 }, 4864, -3840, 0, 1024 },
};
/* clang-format on */

/* 0x801019E4 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x2D, 0, 0, 0, { 0, 0, 0, 0 }, -48, 0, -32, 0 },
};

/* 0x801019F8 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 0, 1, 0, { 0, 0, 0, 0 }, 48, 0, -32, 0 },
};

/* 0x80101A0C in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 0, 2, 0, { 0, 0, 0, 0 }, 56, -48, 80, 0 },
};

/* 0x80101A20 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x2D, 0, 3, 0, { 0, 0, 0, 0 }, -56, -48, 80, 0 },
};

/* 0x80101A34 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot8Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 0, 4, 0, { 0, 0, 0, 0 }, 0, -72, 144, 0 },
};

/* 0x80101A48 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
SceneWord g_ninoEvent32CameraScript[66] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(642, -3754, -2080),
    SCENE_CAMERA_ANGLE(-154, 112, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 452, -4346, -5904),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 102, 112, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoEvent32Slot1Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot2Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot3Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_ninoEvent32Slot2Spawn),
    SCENE_REMOVE(g_ninoEvent32Slot3Spawn),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 208, -64, -194),
    SCENE_CAMERA_ANGLE(3254, 96, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_ninoEvent32Slot4Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot5Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot6Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot7Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot8Spawn),
    SCENE_FOCUS_AT(0, -64, 168),
    SCENE_CAMERA_ANGLE(0, 182, 560),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1c_2_scripts[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3DCameraScript, sizeof(g_ninoEvent3DCameraScript)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3DSlot0Spawn, sizeof(g_ninoEvent3DSlot0Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3DCameraScript, sizeof(g_ninoEvent3DCameraScript)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3DSlot0Spawn, sizeof(g_ninoEvent3DSlot0Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3DCameraScript, sizeof(g_ninoEvent3DCameraScript)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3DSlot0Spawn, sizeof(g_ninoEvent3DSlot0Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3DCameraScript, sizeof(g_ninoEvent3DCameraScript)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3DSlot0Spawn, sizeof(g_ninoEvent3DSlot0Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32CameraScript, sizeof(g_ninoEvent32CameraScript)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot1Spawn, sizeof(g_ninoEvent32Slot1Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot2Spawn, sizeof(g_ninoEvent32Slot2Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot3Spawn, sizeof(g_ninoEvent32Slot3Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot4Spawn, sizeof(g_ninoEvent32Slot4Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot5Spawn, sizeof(g_ninoEvent32Slot5Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot6Spawn, sizeof(g_ninoEvent32Slot6Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot7Spawn, sizeof(g_ninoEvent32Slot7Spawn)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot8Spawn, sizeof(g_ninoEvent32Slot8Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32CameraScript, sizeof(g_ninoEvent32CameraScript)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot1Spawn, sizeof(g_ninoEvent32Slot1Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot2Spawn, sizeof(g_ninoEvent32Slot2Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot3Spawn, sizeof(g_ninoEvent32Slot3Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot4Spawn, sizeof(g_ninoEvent32Slot4Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot5Spawn, sizeof(g_ninoEvent32Slot5Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot6Spawn, sizeof(g_ninoEvent32Slot6Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot7Spawn, sizeof(g_ninoEvent32Slot7Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot8Spawn, sizeof(g_ninoEvent32Slot8Spawn)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CCameraScript, sizeof(g_mandaEvent1CCameraScript)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CSlot1Spawn, sizeof(g_mandaEvent1CSlot1Spawn)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CSlot2Spawn, sizeof(g_mandaEvent1CSlot2Spawn)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CCameraScript, sizeof(g_mandaEvent1CCameraScript)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CSlot1Spawn, sizeof(g_mandaEvent1CSlot1Spawn)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CSlot2Spawn, sizeof(g_mandaEvent1CSlot2Spawn)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24CameraScript, sizeof(g_calbaniaEvent24CameraScript)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24Slot0Spawn, sizeof(g_calbaniaEvent24Slot0Spawn)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24Slot1Spawn, sizeof(g_calbaniaEvent24Slot1Spawn)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24Slot2Spawn, sizeof(g_calbaniaEvent24Slot2Spawn)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event31CameraScript, sizeof(g_stage46Event31CameraScript)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event31Slot1Spawn, sizeof(g_stage46Event31Slot1Spawn)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event31Slot2Spawn, sizeof(g_stage46Event31Slot2Spawn)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event31Slot3Spawn, sizeof(g_stage46Event31Slot3Spawn)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event31Slot4Spawn, sizeof(g_stage46Event31Slot4Spawn)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event31Slot5Spawn, sizeof(g_stage46Event31Slot5Spawn)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event3CCameraScript, sizeof(g_stage46Event3CCameraScript)},
    {0},
};
