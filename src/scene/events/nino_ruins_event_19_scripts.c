#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoRuinsEvent19Klaymoor[];
extern EntitySpawn g_ninoRuinsEvent19Bola[];

/* 0x800FA97C in DAT/ST3501T.BIN */
SceneWord g_ninoRuinsEvent19CameraScript[] = {
    SCENE_AT_FRAME(0),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoRuinsEvent19Klaymoor),
    SCENE_FOCUS_AT(0, -48, -2338),
    SCENE_CAMERA_ANGLE(2048, 4176, 704),

    SCENE_AT_CUE(1, 60),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 120, 0, -224, -2338),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 120, 2048, 4080, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-100, -208, -1796),
    SCENE_CAMERA_ANGLE(3584, 48, 704),

    SCENE_AT_CUE(2, 255),
    SCENE_FOCUS_AT(-32, -176, -2280),
    SCENE_CAMERA_ANGLE(2144, 112, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(16, -192, -1790),
    SCENE_CAMERA_ANGLE(1616, 4000, 704),

    SCENE_AT_CUE(3, 15),
    SCENE_SPAWN(g_ninoRuinsEvent19Bola),

    SCENE_AT_CUE(3, 80),
    SCENE_FOCUS_AT(284, -400, -2300),
    SCENE_CAMERA_ANGLE(1744, 3968, 704),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(16, -192, -1790),
    SCENE_CAMERA_ANGLE(1616, 4000, 704),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_19_scripts[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19CameraScript, sizeof(g_ninoRuinsEvent19CameraScript)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19CameraScript, sizeof(g_ninoRuinsEvent19CameraScript)},
    {0},
};
