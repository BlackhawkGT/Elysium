#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* clang-format off */
/* 0x8010828C in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3ESlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -2048, 2048, 0 },
};
/* clang-format on */

/* 0x801082A0 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3ESlot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x30, 1, 0, 0, { 0, 0, 0, 0 }, -3840, -2048, -2944, 2048 },
};

/* 0x801082B4 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3ESlot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, -2688, -2048, -2048, 2048 },
};

/* 0x801082C8 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3ESlot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x5B, 0, 0, 0, { 0, 0, 0, 0 }, -2755, -2048, 384, 0 },
};

/* 0x801082DC in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3ESlot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x5C, 0, 0, 0, { 0, 0, 0, 0 }, -2651, -2048, 690, 0 },
};

/* 0x801082F0 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
SceneWord g_ninoEvent3ECameraScript[59] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent3ESlot1Spawn),
    SCENE_SPAWN(g_ninoEvent3ESlot3Spawn),
    SCENE_SPAWN(g_ninoEvent3ESlot4Spawn),
    SCENE_SPAWN(g_ninoEvent3ESlot5Spawn),
    SCENE_SPAWN(g_ninoEvent3ESlot6Spawn),
    SCENE_FOCUS_AT(-2572, -2272, 458),
    SCENE_CAMERA_ANGLE(2198, 400, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 100, -2752, -2215, -1906),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 100, 2198, 144, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-2510, -2208, -1720),
    SCENE_CAMERA_ANGLE(454, 4092, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_ninoEvent3ESlot6Spawn),
    SCENE_REMOVE(g_ninoEvent3ECameraScript), /* this script itself, just past the end of the table before it */
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-2972, -2248, -2452),
    SCENE_CAMERA_ANGLE(2414, 4025, 681),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3e_scripts[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ECameraScript, sizeof(g_ninoEvent3ECameraScript)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESlot1Spawn, sizeof(g_ninoEvent3ESlot1Spawn)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESlot3Spawn, sizeof(g_ninoEvent3ESlot3Spawn)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESlot4Spawn, sizeof(g_ninoEvent3ESlot4Spawn)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESlot5Spawn, sizeof(g_ninoEvent3ESlot5Spawn)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESlot6Spawn, sizeof(g_ninoEvent3ESlot6Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ECameraScript, sizeof(g_ninoEvent3ECameraScript)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESlot1Spawn, sizeof(g_ninoEvent3ESlot1Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESlot3Spawn, sizeof(g_ninoEvent3ESlot3Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESlot4Spawn, sizeof(g_ninoEvent3ESlot4Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESlot5Spawn, sizeof(g_ninoEvent3ESlot5Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESlot6Spawn, sizeof(g_ninoEvent3ESlot6Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ECameraScript, sizeof(g_ninoEvent3ECameraScript)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESlot1Spawn, sizeof(g_ninoEvent3ESlot1Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESlot3Spawn, sizeof(g_ninoEvent3ESlot3Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESlot4Spawn, sizeof(g_ninoEvent3ESlot4Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESlot5Spawn, sizeof(g_ninoEvent3ESlot5Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESlot6Spawn, sizeof(g_ninoEvent3ESlot6Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ECameraScript, sizeof(g_ninoEvent3ECameraScript)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESlot1Spawn, sizeof(g_ninoEvent3ESlot1Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESlot3Spawn, sizeof(g_ninoEvent3ESlot3Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESlot4Spawn, sizeof(g_ninoEvent3ESlot4Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESlot5Spawn, sizeof(g_ninoEvent3ESlot5Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESlot6Spawn, sizeof(g_ninoEvent3ESlot6Spawn)},
    {0},
};
