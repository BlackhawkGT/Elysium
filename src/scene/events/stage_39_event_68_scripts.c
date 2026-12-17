#include "entity_spawn.h"
#include "late_scene_entry_steps.h"
#include "player.h"
#include "scene_script.h"
#include "entity.h"

/* Entities the camera script spawns and removes. */
/* 0x800F1FC0 */
EntitySpawn g_stage39Event68Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -184, 0 },
};

/* 0x800F1FD4 */
EntitySpawn g_stage39Event68Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x63, 0, 2, 0, { 0, 0, 0, 0 }, -160, 0, 160, 3584 },
};

/* 0x800F1FE8 */
EntitySpawn g_stage39Event68Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x47, 0, 0, 0, { 0, 0, 0, 0 }, 0, -103, -213, 0 },
};

/* 0x800F1FFC */
SceneWord g_stage39Event68CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_stage39Event68Slot0Spawn),
    SCENE_SPAWN(g_stage39Event68Slot1Spawn),
    SCENE_SPAWN(g_stage39Event68Slot2Spawn),
    SCENE_FOCUS_AT(0, 0, 0),
    SCENE_CAMERA_ANGLE(3744, 404, 700),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_39_event_68_scripts[] = {
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event68CameraScript, sizeof(g_stage39Event68CameraScript)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event68Slot0Spawn, sizeof(g_stage39Event68Slot0Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event68Slot1Spawn, sizeof(g_stage39Event68Slot1Spawn)},
    {"DAT/ST3901T.BIN", (void *)&g_stage39Event68Slot2Spawn, sizeof(g_stage39Event68Slot2Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event68CameraScript, sizeof(g_stage39Event68CameraScript)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event68Slot0Spawn, sizeof(g_stage39Event68Slot0Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event68Slot1Spawn, sizeof(g_stage39Event68Slot1Spawn)},
    {"DAT/ST39T.BIN", (void *)&g_stage39Event68Slot2Spawn, sizeof(g_stage39Event68Slot2Spawn)},
    {0},
};
