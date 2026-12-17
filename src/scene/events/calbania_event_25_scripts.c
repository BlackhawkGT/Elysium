#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x801031B0 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EntitySpawn g_calbaniaEvent25Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x71, 0, 3, 0, { 0, 0, 0, 0 }, 480, 0, 2624, 608 },
};

/* clang-format off */
/* 0x801031D8 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EntitySpawn g_calbaniaEvent25Spawns[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x71, 0, 4, 0, { 0, 0, 0, 0 }, 480, 0, 2624, 608 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, -59, -56, 118, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x2D, 2, 1, 0, { 0, 0, 0, 0 }, 0, -80, 192, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 2, 2, 0, { 0, 0, 0, 0 }, 59, -56, 118, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 2, 1, 0, { 1, 0, 0, 0 }, -618, -1152, 1918, 2656 },
};
/* clang-format on */

/* 0x80103294 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
SceneWord g_calbaniaEvent25Commands[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-512, -1200, 2687),
    SCENE_CAMERA_ANGLE(1024, 608, 700),
    SCENE_SPAWN(g_calbaniaEvent25Slot0Spawn),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-167, -221, 2214),
    SCENE_CAMERA_ANGLE(2687, 3920, 704),

    SCENE_AT_CUE(2, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-59, -99, 524),
    SCENE_CAMERA_ANGLE(4005, 59, 676),
    SCENE_SPAWN(&g_calbaniaEvent25Spawns[1]),
    SCENE_SPAWN(&g_calbaniaEvent25Spawns[2]),
    SCENE_SPAWN(&g_calbaniaEvent25Spawns[3]),

    SCENE_AT_CUE(3, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-1034, -573, 1663),
    SCENE_CAMERA_ANGLE(2717, 3857, 1515),

    SCENE_AT_CUE(4, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(1177, -304, 2511),
    SCENE_CAMERA_ANGLE(900, 4008, 1520),

    SCENE_AT_CUE(4, 291),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 8, 1177, -304, 2489),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_25_scripts[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25Commands, sizeof(g_calbaniaEvent25Commands)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25Slot0Spawn, sizeof(g_calbaniaEvent25Slot0Spawn)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25Spawns, sizeof(g_calbaniaEvent25Spawns)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25Commands, sizeof(g_calbaniaEvent25Commands)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25Slot0Spawn, sizeof(g_calbaniaEvent25Slot0Spawn)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25Spawns, sizeof(g_calbaniaEvent25Spawns)},
    {0},
};
