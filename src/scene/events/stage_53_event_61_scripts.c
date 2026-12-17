#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_stage53Event61Slot0Spawn[];
extern EntitySpawn g_stage53Event61Slot1Spawn[];
extern EntitySpawn g_stage53Event61Slot2Spawn[];
extern EntitySpawn g_stage53Event61Slot3Spawn[];

/* 0x800EF190 in DAT/ST5301T.BIN */
SceneWord g_stage53Event61CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage53Event61Slot0Spawn),
    SCENE_SPAWN(g_stage53Event61Slot1Spawn),
    SCENE_FOCUS_AT(59, -107, -82),
    SCENE_CAMERA_ANGLE(3820, 3994, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage53Event61Slot2Spawn),
    SCENE_SPAWN(g_stage53Event61Slot3Spawn),
    SCENE_FOCUS_AT(115, -166, -38),
    SCENE_CAMERA_ANGLE(3731, 53, 0),

    SCENE_AT_CUE(1, 112),
    SCENE_GLIDE_FOCUS(GLIDE_SPEED_UP, 110, 115, -166, -800),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(g_stage53Event61Slot0Spawn),
    SCENE_SPAWN(g_stage53Event61Slot1Spawn),
    SCENE_FOCUS_AT(59, -107, -82),
    SCENE_CAMERA_ANGLE(3820, 3994, 0),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_61_scripts[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event61CameraScript, sizeof(g_stage53Event61CameraScript)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event61CameraScript, sizeof(g_stage53Event61CameraScript)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event61CameraScript, sizeof(g_stage53Event61CameraScript)},
    {0},
};
