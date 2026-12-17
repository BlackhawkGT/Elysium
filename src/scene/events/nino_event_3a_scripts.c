#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x801081F4 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
EntitySpawn g_ninoEvent3ASlot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x5E, 1, 0, 0, { 0, 0, 0, 0 }, -128, -1, 0, 3072 },
};

/* 0x80108208 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
EntitySpawn g_ninoEvent3ASlot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x5E, 1, 1, 0, { 0, 0, 0, 0 }, -128, -2816, 0, 3072 },
};

/* 0x8010821C in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
EntitySpawn g_ninoEvent3ASlot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x69, 0, 0, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};

/* 0x80108230 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
EntitySpawn g_ninoEvent3ASlot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x54, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -3840, 1024, 0 },
};

/* clang-format off */
/* 0x80108244 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
EntitySpawn g_ninoEvent3ASlots5To7Spawns[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x5E, 1, 2, 0, { 0, 0, 0, 0 }, -128, -3424, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x5E, 0, 0, 0, { 0, 0, 0, 0 }, -128, -3393, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x38, 0, 0, 0, { 0, 0, 0, 0 }, 9728, -3328, 0, 128 },
};
/* clang-format on */

/* 0x801082CC in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
SceneWord g_ninoEvent3ACameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent3ASlot1Spawn),
    SCENE_FOCUS_ON_PLAYER(-344, -144, -208),
    SCENE_CAMERA_ANGLE(2806, 0, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_FRAME(324),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 50, -142, -480, -389),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 50, 2806, -320, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoEvent3ASlot2Spawn),
    SCENE_FOCUS_AT(318, -3606, -214),
    SCENE_CAMERA_ANGLE(3430, 96, 704),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 150, 752, -3942, -462),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_ninoEvent3ASlot3Spawn),
    SCENE_FOCUS_AT(-405, -150, 329),
    SCENE_CAMERA_ANGLE(3357, 4062, 700),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_ninoEvent3ASlot4Spawn),
    SCENE_FOCUS_AT(1059, -4114, 823),
    SCENE_CAMERA_ANGLE(1561, 3762, 1712),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_ninoEvent3ASlots5To7Spawns),
    SCENE_FOCUS_AT(-509, -3606, 274),
    SCENE_CAMERA_ANGLE(3069, 4041, 705),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3a_scripts[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ACameraScript, sizeof(g_ninoEvent3ACameraScript)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASlot1Spawn, sizeof(g_ninoEvent3ASlot1Spawn)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASlot2Spawn, sizeof(g_ninoEvent3ASlot2Spawn)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASlot3Spawn, sizeof(g_ninoEvent3ASlot3Spawn)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASlot4Spawn, sizeof(g_ninoEvent3ASlot4Spawn)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASlots5To7Spawns, sizeof(g_ninoEvent3ASlots5To7Spawns)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ACameraScript, sizeof(g_ninoEvent3ACameraScript)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASlot1Spawn, sizeof(g_ninoEvent3ASlot1Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASlot2Spawn, sizeof(g_ninoEvent3ASlot2Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASlot3Spawn, sizeof(g_ninoEvent3ASlot3Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASlot4Spawn, sizeof(g_ninoEvent3ASlot4Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASlots5To7Spawns, sizeof(g_ninoEvent3ASlots5To7Spawns)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ACameraScript, sizeof(g_ninoEvent3ACameraScript)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASlot1Spawn, sizeof(g_ninoEvent3ASlot1Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASlot2Spawn, sizeof(g_ninoEvent3ASlot2Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASlot3Spawn, sizeof(g_ninoEvent3ASlot3Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASlot4Spawn, sizeof(g_ninoEvent3ASlot4Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASlots5To7Spawns, sizeof(g_ninoEvent3ASlots5To7Spawns)},
    {0},
};
