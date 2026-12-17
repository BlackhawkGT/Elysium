#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x800FCF9C in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
EntitySpawn g_forbiddenIslandEvent28Part0Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1616, 4608, 0 },
};

/* 0x800FCFB0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
EntitySpawn g_forbiddenIslandEvent28Part0Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 512, -1184, 4608, 0 },
};

/* 0x800FCFC4 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
EntitySpawn g_forbiddenIslandEvent28Part1Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x34, 3, 0, 0, { 0, 0, 0, 0 }, 512, -400, 4608, 0 },
};

/* 0x800FCFD8 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
EntitySpawn g_forbiddenIslandEvent28ChangeAreaSpawns[2] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x34, 2, 0, 2, { 0, 0, 0, 0 }, 512, -400, 4608, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 512, -2640, 4608, 0 },
};

/* 0x800FD000 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
EntitySpawn g_forbiddenIslandEvent28Part1Slot5Spawn[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FD028 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
SceneWord g_forbiddenIslandEvent28CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_forbiddenIslandEvent28Part0Slot0Spawn),
    SCENE_SPAWN(g_forbiddenIslandEvent28Part0Slot1Spawn),
    SCENE_PLACE_PLAYER(512, -1150, 4410, 2048),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(527, -1292, 3299),
    SCENE_CAMERA_ANGLE(0, 0, 800),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(527, -1292, 4835),
    SCENE_CAMERA_ANGLE(0, 0, 800),

    SCENE_AT_PART(1, 0),
    SCENE_SPAWN(&g_forbiddenIslandEvent28ChangeAreaSpawns[1]),
    SCENE_SPAWN(g_forbiddenIslandEvent28Part1Slot5Spawn),
    SCENE_SPAWN(g_forbiddenIslandEvent28Part1Slot2Spawn),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(0, -160, 0),
    SCENE_CAMERA_ANGLE(0, 83, 704),

    SCENE_AT_CUE(1, 30),
    SCENE_FOCUS_ON_PLAYER(0, -160, 0),
    SCENE_CAMERA_ANGLE(0, 83, 704),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 30, 0, -45, 704),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 30, 0, -224, 0),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_forbidden_island_event_28_scripts[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28CameraScript, sizeof(g_forbiddenIslandEvent28CameraScript)},
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28ChangeAreaSpawns, sizeof(g_forbiddenIslandEvent28ChangeAreaSpawns)},
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28Part0Slot0Spawn, sizeof(g_forbiddenIslandEvent28Part0Slot0Spawn)},
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28Part0Slot1Spawn, sizeof(g_forbiddenIslandEvent28Part0Slot1Spawn)},
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28Part1Slot2Spawn, sizeof(g_forbiddenIslandEvent28Part1Slot2Spawn)},
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent28Part1Slot5Spawn, sizeof(g_forbiddenIslandEvent28Part1Slot5Spawn)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28CameraScript, sizeof(g_forbiddenIslandEvent28CameraScript)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28ChangeAreaSpawns, sizeof(g_forbiddenIslandEvent28ChangeAreaSpawns)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28Part0Slot0Spawn, sizeof(g_forbiddenIslandEvent28Part0Slot0Spawn)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28Part0Slot1Spawn, sizeof(g_forbiddenIslandEvent28Part0Slot1Spawn)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28Part1Slot2Spawn, sizeof(g_forbiddenIslandEvent28Part1Slot2Spawn)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent28Part1Slot5Spawn, sizeof(g_forbiddenIslandEvent28Part1Slot5Spawn)},
    {0},
};
