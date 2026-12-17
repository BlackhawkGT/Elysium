#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x800FE248 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn g_saulKadaEvent5ESlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x72, 0, 1, 0, { 0, 0, 0, 0 }, -896, -256, -128, 1928 },
};

/* 0x800FE25C in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn g_saulKadaEvent5ESlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x0C, 0, 3, 0, { 0, 0, 0, 0 }, -896, -256, 0, 960 },
};

/* 0x800FE270 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn g_saulKadaEvent5ESlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x0C, 0, 4, 0, { 0, 0, 0, 0 }, -712, -256, -208, 0 },
};

/* 0x800FE284 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn g_saulKadaEvent5ESlot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x0C, 0, 5, 0, { 0, 0, 0, 0 }, -983, -256, -227, 2720 },
};

/* clang-format off */
/* 0x800FE298 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn g_saulKadaEvent5ESlot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, 712, -1536, -1664, 2296 },
};

/* 0x800FE2AC in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn g_saulKadaEvent5ESlot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x06, 0, 1, 0, { 0, 0, 0, 0 }, 712, -512, -1664, 2296 },
};
/* clang-format on */

/* 0x800FE2C0 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
SceneWord g_saulKadaEvent5ECameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_saulKadaEvent5ESlot0Spawn),
    SCENE_SPAWN(g_saulKadaEvent5ESlot1Spawn),
    SCENE_SPAWN(g_saulKadaEvent5ESlot2Spawn),
    SCENE_SPAWN(g_saulKadaEvent5ESlot3Spawn),
    SCENE_FOCUS_AT(-917, -328, -92),
    SCENE_CAMERA_ANGLE(1528, 4080, 310),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_saulKadaEvent5ESlot4Spawn),
    SCENE_FOCUS_AT(-827, -326, -150),
    SCENE_CAMERA_ANGLE(1528, 4128, 214),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_saulKadaEvent5ESlot4Spawn),
    SCENE_SPAWN(g_saulKadaEvent5ESlot5Spawn),
    SCENE_FOCUS_AT(329, -586, -500),
    SCENE_CAMERA_ANGLE(1832, 48, 310),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 180, 1832, -464, 310),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_event_5e_scripts[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ECameraScript, sizeof(g_saulKadaEvent5ECameraScript)},
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESlot0Spawn, sizeof(g_saulKadaEvent5ESlot0Spawn)},
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESlot1Spawn, sizeof(g_saulKadaEvent5ESlot1Spawn)},
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESlot2Spawn, sizeof(g_saulKadaEvent5ESlot2Spawn)},
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESlot3Spawn, sizeof(g_saulKadaEvent5ESlot3Spawn)},
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESlot4Spawn, sizeof(g_saulKadaEvent5ESlot4Spawn)},
    {"DAT/ST3C01T.BIN", (void *)&g_saulKadaEvent5ESlot5Spawn, sizeof(g_saulKadaEvent5ESlot5Spawn)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ECameraScript, sizeof(g_saulKadaEvent5ECameraScript)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESlot0Spawn, sizeof(g_saulKadaEvent5ESlot0Spawn)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESlot1Spawn, sizeof(g_saulKadaEvent5ESlot1Spawn)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESlot2Spawn, sizeof(g_saulKadaEvent5ESlot2Spawn)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESlot3Spawn, sizeof(g_saulKadaEvent5ESlot3Spawn)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESlot4Spawn, sizeof(g_saulKadaEvent5ESlot4Spawn)},
    {"DAT/ST3CT.BIN", (void *)&g_saulKadaEvent5ESlot5Spawn, sizeof(g_saulKadaEvent5ESlot5Spawn)},
    {0},
};
