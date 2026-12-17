#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* 0x80107BD4 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent36Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x62, 0, 2, 0, { 0, 0, 0, 0 }, 0, -3456, 2624, 0 },
};

/* clang-format off */
/* 0x80107BE8 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent36Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -2048, 2048, 0 },
};
/* clang-format on */

/* 0x80107C64 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
SceneWord g_ninoEvent36CameraScript[49] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent36Slot1Spawn),
    SCENE_FOCUS_AT(1405, -2896, -2490),
    SCENE_CAMERA_ANGLE(3942, 4080, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 45, 235, -2896, 1779),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 45, 3942, 4080, 704),

    SCENE_AT_CUE(0, 45),
    SCENE_SPAWN(g_ninoEvent36Slot0Spawn),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-2588, -2134, 772),
    SCENE_CAMERA_ANGLE(3734, 96, 608),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_36_scripts[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36CameraScript, sizeof(g_ninoEvent36CameraScript)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36Slot0Spawn, sizeof(g_ninoEvent36Slot0Spawn)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36Slot1Spawn, sizeof(g_ninoEvent36Slot1Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36CameraScript, sizeof(g_ninoEvent36CameraScript)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36Slot0Spawn, sizeof(g_ninoEvent36Slot0Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36Slot1Spawn, sizeof(g_ninoEvent36Slot1Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36CameraScript, sizeof(g_ninoEvent36CameraScript)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36Slot0Spawn, sizeof(g_ninoEvent36Slot0Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36Slot1Spawn, sizeof(g_ninoEvent36Slot1Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36CameraScript, sizeof(g_ninoEvent36CameraScript)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36Slot0Spawn, sizeof(g_ninoEvent36Slot0Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36Slot1Spawn, sizeof(g_ninoEvent36Slot1Spawn)},
    {0},
};
