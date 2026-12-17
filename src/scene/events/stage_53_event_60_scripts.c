#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x800EEE28 in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
/* clang-format off */
EntitySpawn g_stage53Event60Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x02, 0x7A, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1120, -768, 3072 },
};
/* clang-format on */

/* 0x800EEE3C in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
/* clang-format off */
EntitySpawn g_stage53Event60Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 1, SPAWN_ACTOR, 0x02, 0x7B, 0, 0, 0, { 0, 0, 0, 0 }, -3136, -1120, -768, 3072 },
};
/* clang-format on */

/* 0x800EEE50 in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
EntitySpawn g_stage53Event60Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x3A, 0, 0, 0, { 0, 0, 0, 0 }, -3584, -1120, 128, 3072 },
};

/* 0x800EEE64 in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
EntitySpawn g_stage53Event60Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x24, 0, 0, 0, { 0, 0, 0, 0 }, -2500, -1248, 384, 3432 },
};

/* 0x800EEE78 in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
EntitySpawn g_stage53Event60Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x09, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 87, 0 },
};

/* 0x800EEE8C in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
EntitySpawn g_stage53Event60Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x72, 0, 0, 0, { 0, 0, 0, 0 }, -56, 0, 149, 0 },
};

/* 0x800EEEA0 in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
EntitySpawn g_stage53Event60Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x69, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 212, 0 },
};

/* 0x800EEEB4 in DAT/ST5301T.BIN, DAT/ST5302T.BIN and DAT/ST53T.BIN */
SceneWord g_stage53Event60CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_stage53Event60Slot0Spawn),
    SCENE_SPAWN(g_stage53Event60Slot1Spawn),
    SCENE_SPAWN(g_stage53Event60Slot2Spawn),
    SCENE_FOCUS_AT(-1680, -2178, 1411),
    SCENE_CAMERA_ANGLE(1924, 204, 780),

    SCENE_AT_CUE(0, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 200, -2266, -2178, 1293),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 200, 2342, 204, 780),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(2, 0, -252, 0),
    SCENE_CAMERA_ANGLE(1558, -64, 664),

    SCENE_AT_CUE(1, 320),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 0, -348, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 2714, -64, 1032),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_SPAWN(g_stage53Event60Slot3Spawn),
    SCENE_FOCUS_ON_ENTITY(2, -48, -240, 100),
    SCENE_CAMERA_ANGLE(2896, -40, 664),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(3, 32, -176, -32),
    SCENE_CAMERA_ANGLE(3280, -60, 200),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(2, -40, -272, -14),
    SCENE_CAMERA_ANGLE(2180, -60, 656),

    SCENE_AT_CUE(5, 0),
    SCENE_REMOVE(g_stage53Event60Slot3Spawn),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(2, -40, -248, -14),
    SCENE_CAMERA_ANGLE(2180, -60, 400),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage53Event60Slot4Spawn),
    SCENE_SPAWN(g_stage53Event60Slot5Spawn),
    SCENE_FOCUS_AT(65, -124, -98),
    SCENE_CAMERA_ANGLE(3817, 4046, 0),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage53Event60Slot6Spawn),
    SCENE_FOCUS_AT(65, -151, 82),
    SCENE_CAMERA_ANGLE(3759, 77, 0),

    SCENE_AT_CUE(8, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage53Event60Slot4Spawn),
    SCENE_SPAWN(g_stage53Event60Slot5Spawn),
    SCENE_FOCUS_AT(203, -150, -3),
    SCENE_CAMERA_ANGLE(3377, 10, 0),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_60_scripts[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60CameraScript, sizeof(g_stage53Event60CameraScript)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot0Spawn, sizeof(g_stage53Event60Slot0Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot1Spawn, sizeof(g_stage53Event60Slot1Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot2Spawn, sizeof(g_stage53Event60Slot2Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot3Spawn, sizeof(g_stage53Event60Slot3Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot4Spawn, sizeof(g_stage53Event60Slot4Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot5Spawn, sizeof(g_stage53Event60Slot5Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Slot6Spawn, sizeof(g_stage53Event60Slot6Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60CameraScript, sizeof(g_stage53Event60CameraScript)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot0Spawn, sizeof(g_stage53Event60Slot0Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot1Spawn, sizeof(g_stage53Event60Slot1Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot2Spawn, sizeof(g_stage53Event60Slot2Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot3Spawn, sizeof(g_stage53Event60Slot3Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot4Spawn, sizeof(g_stage53Event60Slot4Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot5Spawn, sizeof(g_stage53Event60Slot5Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Slot6Spawn, sizeof(g_stage53Event60Slot6Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60CameraScript, sizeof(g_stage53Event60CameraScript)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot0Spawn, sizeof(g_stage53Event60Slot0Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot1Spawn, sizeof(g_stage53Event60Slot1Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot2Spawn, sizeof(g_stage53Event60Slot2Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot3Spawn, sizeof(g_stage53Event60Slot3Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot4Spawn, sizeof(g_stage53Event60Slot4Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot5Spawn, sizeof(g_stage53Event60Slot5Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Slot6Spawn, sizeof(g_stage53Event60Slot6Spawn)},
    {0},
};
