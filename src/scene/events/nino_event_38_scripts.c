#include "entity_spawn.h"
#include "player.h"
#include "entity.h"
#include "scene_script.h"

/* Entities the camera script spawns. */
/* clang-format off */
/* 0x8010815C in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
EntitySpawn g_ninoEvent38Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 2, 2, 0, { 0, 0, 0, 0 }, 2048, -3200, 2048, 2560 },
};
/* clang-format on */

/* 0x80108170 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
SceneWord g_ninoEvent38CameraScript[21] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent38Slot1Spawn),
    SCENE_FOCUS_AT(1818, -3240, 2416),
    SCENE_CAMERA_ANGLE(870, 112, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_38_scripts[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent38CameraScript, sizeof(g_ninoEvent38CameraScript)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent38Slot1Spawn, sizeof(g_ninoEvent38Slot1Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent38CameraScript, sizeof(g_ninoEvent38CameraScript)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent38Slot1Spawn, sizeof(g_ninoEvent38Slot1Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent38CameraScript, sizeof(g_ninoEvent38CameraScript)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent38Slot1Spawn, sizeof(g_ninoEvent38Slot1Spawn)},
    {0},
};
