#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "stage39_arrival_scene_steps.h"
#include "entity.h"

/* Entities the camera script spawns and removes. */
/* 0x800F18AC */
EntitySpawn g_stage39Event05Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1024, 5990, 0 },
};

/* 0x800F18C0 */
EntitySpawn g_stage39Event05Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -244, 2048 },
};

/* 0x800F18D4 */
EntitySpawn g_stage39Event05Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x47, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -184, 0 },
};

/* 0x800F18E8 */
EntitySpawn g_stage39Event05Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x39, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 448, 0 },
};

/* 0x800F18FC */
EntitySpawn g_stage39Event05Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1024, 6144, 0 },
};

/* 0x800F1910 */
EntitySpawn g_stage39Event05Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x39, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, -184, 0 },
};

/* 0x800F1924 */
EntitySpawn g_stage39Event05Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x63, 0, 1, 0, { 0, 0, 0, 0 }, -256, 0, -156, 3304 },
};

/* 0x800F1938 */
EntitySpawn g_stage39Event05Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x47, 0, 0, 0, { 2, 28, 0, 0 }, 0, 0, -184, 0 },
};

/* 0x800F194C */
SceneWord g_stage39Event05CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage39Event05Slot0Spawn),
    SCENE_FOCUS_AT(0, -1024, 0),
    SCENE_CAMERA_ANGLE(3072, 4000, 12288),

    SCENE_AT_CUE(0, 126),
    SCENE_FOCUS_AT(0, -1024, 0),
    SCENE_CAMERA_ANGLE(2560, 3888, 12800),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 200, 2400, 3984, 3840),

    SCENE_AT_CUE(0, 300),
    SCENE_FOCUS_AT(0, -1024, 0),
    SCENE_CAMERA_ANGLE(-288, 3920, 3312),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 240, 128, -1216, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 240, 256, 3984, 2096),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage39Event05Slot0Spawn),
    SCENE_SPAWN(g_stage39Event05Slot1Spawn),
    SCENE_SPAWN(g_stage39Event05Slot2Spawn),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-16, -140, -232),
    SCENE_CAMERA_ANGLE(432, 3944, 140),

    SCENE_AT_CUE(1, 60),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-32, -144, -252),
    SCENE_CAMERA_ANGLE(456, 124, 100),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(0, -148, -240),
    SCENE_CAMERA_ANGLE(1744, -28, 88),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(0, -132, -216),
    SCENE_CAMERA_ANGLE(540, 128, 152),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage39Event05Slot3Spawn),
    SCENE_FOCUS_AT(0, -144, 428),
    SCENE_CAMERA_ANGLE(384, 3956, 332),

    SCENE_AT_CUE(4, 57),
    SCENE_FOCUS_AT(-40, -144, -228),
    SCENE_CAMERA_ANGLE(112, 136, 144),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 50, 0, -144, -228),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 50, -528, 136, 144),

    SCENE_AT_CUE(5, 0),
    SCENE_REMOVE(g_stage39Event05Slot1Spawn),
    SCENE_REMOVE(g_stage39Event05Slot2Spawn),
    SCENE_REMOVE(g_stage39Event05Slot3Spawn),
    SCENE_SPAWN(g_stage39Event05Slot4Spawn),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(4, 0, 0, 0),
    SCENE_CAMERA_AT(2048, -256, 0),

    SCENE_AT_CUE(6, 0),
    SCENE_REMOVE(g_stage39Event05Slot4Spawn),
    SCENE_MAP_SCALE(2),
    SCENE_CAMERA_ORBITS,
    SCENE_SPAWN(g_stage39Event05Slot7Spawn),
    SCENE_SPAWN(g_stage39Event05Slot5Spawn),
    SCENE_SPAWN(g_stage39Event05Slot6Spawn),
    SCENE_FOCUS_AT(0, -140, -184),
    SCENE_CAMERA_ANGLE(3608, 80, 236),

    SCENE_AT_CUE(6, 100),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 100, 44, -140, -184),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 100, 3612, 44, 144),

    SCENE_AT_CUE(6, 200),
    SCENE_REMOVE(g_stage39Event05Slot6Spawn),

    SCENE_AT_CUE(7, 0),
    SCENE_FOCUS_AT(44, -140, -184),
    SCENE_CAMERA_ANGLE(3612, 44, 144),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 16, 0, -140, -184),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 16, 3824, 0, 116),

    SCENE_AT_CUE(8, 0),
    SCENE_FOCUS_AT(0, -140, -184),
    SCENE_CAMERA_ANGLE(3824, 0, 116),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 16, 44, -140, -184),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 16, 3612, 44, 144),

    SCENE_AT_CUE(9, 0),
    SCENE_FOCUS_AT(32, -140, -184),
    SCENE_CAMERA_ANGLE(80, 44, 144),

    SCENE_AT_CUE(9, 230),
    SCENE_FOCUS_AT(96, -128, -176),
    SCENE_CAMERA_ANGLE(3536, 428, 320),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_39_event_05_scripts[] = {
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05CameraScript, sizeof(g_stage39Event05CameraScript)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot0Spawn, sizeof(g_stage39Event05Slot0Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot1Spawn, sizeof(g_stage39Event05Slot1Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot2Spawn, sizeof(g_stage39Event05Slot2Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot3Spawn, sizeof(g_stage39Event05Slot3Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot4Spawn, sizeof(g_stage39Event05Slot4Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot5Spawn, sizeof(g_stage39Event05Slot5Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot6Spawn, sizeof(g_stage39Event05Slot6Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event05Slot7Spawn, sizeof(g_stage39Event05Slot7Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05CameraScript, sizeof(g_stage39Event05CameraScript)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot0Spawn, sizeof(g_stage39Event05Slot0Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot1Spawn, sizeof(g_stage39Event05Slot1Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot2Spawn, sizeof(g_stage39Event05Slot2Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot3Spawn, sizeof(g_stage39Event05Slot3Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot4Spawn, sizeof(g_stage39Event05Slot4Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot5Spawn, sizeof(g_stage39Event05Slot5Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot6Spawn, sizeof(g_stage39Event05Slot6Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event05Slot7Spawn, sizeof(g_stage39Event05Slot7Spawn)},
    {0},
};
