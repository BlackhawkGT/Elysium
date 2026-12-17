#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns. */
/* 0x80102C90 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
EntitySpawn g_calbaniaEvent21Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x71, 0, 5, 0, { 0, 0, 0, 0 }, -2560, -800, -352, 2048 },
};

/* 0x80102CE4 in DAT/ST3001T.BIN and DAT/ST30T.BIN */
SceneWord g_calbaniaEvent21Commands[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-2375, -690, 373),
    SCENE_CAMERA_ANGLE(2496, 293, 629),

    SCENE_AT_FRAME(1),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 64, -2375, -1028, 373),
    SCENE_SPAWN(g_calbaniaEvent21Slot0Spawn),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-2485, -1320, -593),
    SCENE_CAMERA_ANGLE(1984, 3811, 1167),

    SCENE_AT_CUE(1, 227),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 16, -2530, -1320, -593),

    SCENE_AT_CUE(2, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(679, -3, 3350),
    SCENE_CAMERA_ANGLE(3929, 192, 704),

    SCENE_AT_CUE(3, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-2415, -855, -21),
    SCENE_CAMERA_ANGLE(1450, 232, 752),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_21_scripts[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21Commands, sizeof(g_calbaniaEvent21Commands)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21Slot0Spawn, sizeof(g_calbaniaEvent21Slot0Spawn)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21Commands, sizeof(g_calbaniaEvent21Commands)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21Slot0Spawn, sizeof(g_calbaniaEvent21Slot0Spawn)},
    {0},
};
