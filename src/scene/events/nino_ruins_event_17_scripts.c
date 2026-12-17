#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoRuinsEvent17Klaymoor[];

/* 0x800FA810 in DAT/ST3501T.BIN */
SceneWord g_ninoRuinsEvent17CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(0, -96, 0),
    SCENE_CAMERA_ANGLE(2048, 128, 640),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_ON_PLAYER(-48, -96, 128),
    SCENE_CAMERA_ANGLE(3800, 80, 704),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 3960, 80, 640),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_ninoRuinsEvent17Klaymoor),
    SCENE_FOCUS_AT(0, -480, 128),
    SCENE_CAMERA_ANGLE(2024, 3800, 640),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 24, 0, -160, 128),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 24, 2024, 4064, 640),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(24, -256, -68),
    SCENE_CAMERA_ANGLE(1888, 3984, 400),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_17_scripts[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17CameraScript, sizeof(g_ninoRuinsEvent17CameraScript)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17CameraScript, sizeof(g_ninoRuinsEvent17CameraScript)},
    {0},
};
