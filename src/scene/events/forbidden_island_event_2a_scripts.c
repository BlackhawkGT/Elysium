#include "entity_spawn.h"
#include "player.h"
#include "scene_data.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x800F2FA4 */
EntitySpawn g_forbiddenIslandEvent2ASlot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, 3776, -960, 1792, 0 },
};

/* 0x800F2FB8 */
EntitySpawn g_forbiddenIslandEvent2ASlot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, 0x08, 0x28, 0, 0, 0, { 128, 0, 0, 0 }, 2816, -1152, 12464, 0 },
};

/* 0x800F2FCC - a Wolfon (actor type 0x3B) */
EntitySpawn g_forbiddenIslandEvent2ASlot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x3B, 1, 0, 0, { 0, 0, 0, 0 }, 3072, -1990, 10944, 128 },
};

/* 0x800F301C */
SceneWord g_forbiddenIslandEvent2ACameraScript[72] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(3812, -1291, 2456),
    SCENE_CAMERA_ANGLE(1824, 448, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(3718, -1312, 2020),
    SCENE_CAMERA_ANGLE(1760, 3728, 704),

    SCENE_AT_CUE(1, 30),
    SCENE_SPAWN(g_forbiddenIslandEvent2ASlot0Spawn),
    SCENE_SPAWN(g_forbiddenIslandEvent2ASlot1Spawn),
    SCENE_SPAWN(g_forbiddenIslandEvent2ASlot2Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(4071, -1664, 1787),
    SCENE_CAMERA_ANGLE(4016, 400, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(4142, -1152, 3079),
    SCENE_CAMERA_ANGLE(4016, 3968, 704),

    SCENE_AT_CUE(3, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 150, 3046, -2128, 11148),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 150, 4016, 3968, 704),

    SCENE_AT_CUE(3, 255),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(2, 0, 0, 0),
    SCENE_CAMERA_AT(3257, -1408, 9526),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_forbidden_island_event_2a_scripts[] = {
    {"DAT/ST1101T.BIN", (void *)&g_forbiddenIslandEvent2ACameraScript, sizeof(g_forbiddenIslandEvent2ACameraScript)},
    {"DAT/ST1101T.BIN", (void *)&g_forbiddenIslandEvent2ASlot0Spawn, sizeof(g_forbiddenIslandEvent2ASlot0Spawn)},
    {"DAT/ST1101T.BIN", (void *)&g_forbiddenIslandEvent2ASlot1Spawn, sizeof(g_forbiddenIslandEvent2ASlot1Spawn)},
    {"DAT/ST1101T.BIN", (void *)&g_forbiddenIslandEvent2ASlot2Spawn, sizeof(g_forbiddenIslandEvent2ASlot2Spawn)},
    {"DAT/ST11T.BIN", (void *)&g_forbiddenIslandEvent2ACameraScript, sizeof(g_forbiddenIslandEvent2ACameraScript)},
    {"DAT/ST11T.BIN", (void *)&g_forbiddenIslandEvent2ASlot0Spawn, sizeof(g_forbiddenIslandEvent2ASlot0Spawn)},
    {"DAT/ST11T.BIN", (void *)&g_forbiddenIslandEvent2ASlot1Spawn, sizeof(g_forbiddenIslandEvent2ASlot1Spawn)},
    {"DAT/ST11T.BIN", (void *)&g_forbiddenIslandEvent2ASlot2Spawn, sizeof(g_forbiddenIslandEvent2ASlot2Spawn)},
    {0},
};
