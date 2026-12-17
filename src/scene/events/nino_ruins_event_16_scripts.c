#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoRuinsEvent16Klaymoor[];

/* 0x800FA708 in DAT/ST3501T.BIN */
SceneWord g_ninoRuinsEvent16CameraScript[] = {
    SCENE_AT_FRAME(0),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoRuinsEvent16Klaymoor),
    SCENE_FOCUS_AT(-28, -384, -2016),
    SCENE_CAMERA_ANGLE(2092, 3888, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(100, -224, -1672),
    SCENE_CAMERA_ANGLE(1804, 3936, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-36, -224, -1600),
    SCENE_CAMERA_ANGLE(492, 128, 704),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_16_scripts[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent16CameraScript, sizeof(g_ninoRuinsEvent16CameraScript)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent16CameraScript, sizeof(g_ninoRuinsEvent16CameraScript)},
    {0},
};
