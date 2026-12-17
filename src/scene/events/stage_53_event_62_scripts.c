#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_stage53Event62Slot0Spawn[];
extern EntitySpawn g_stage53Event62Slot1Spawn[];
extern EntitySpawn g_stage53Event62Slot2Spawn[];

/* 0x800EF2F8 in DAT/ST5301T.BIN */
SceneWord g_stage53Event62CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage53Event62Slot0Spawn),
    SCENE_SPAWN(g_stage53Event62Slot1Spawn),
    SCENE_FOCUS_AT(59, -107, -82),
    SCENE_CAMERA_ANGLE(3820, 3994, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-15, -142, 13),
    SCENE_CAMERA_ANGLE(3896, 3932, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_stage53Event62Slot2Spawn),
    SCENE_FOCUS_ON_PLAYER(0, -180, -48),
    SCENE_CAMERA_ANGLE(2967, 61, 644),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_62_scripts[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62CameraScript, sizeof(g_stage53Event62CameraScript)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62CameraScript, sizeof(g_stage53Event62CameraScript)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62CameraScript, sizeof(g_stage53Event62CameraScript)},
    {0},
};
