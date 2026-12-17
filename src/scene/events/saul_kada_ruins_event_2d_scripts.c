#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_saulKadaRuinsEvent2DWojigairon[];

/* 0x800F6C10 in DAT/ST3302T.BIN */
SceneWord g_saulKadaRuinsEvent2DCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOG_NEAR(10),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-161, -428, 512),
    SCENE_CAMERA_ANGLE(3072, 72, -1016),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-3032, -340, 512),
    SCENE_CAMERA_ANGLE(1024, 72, -1016),
    SCENE_SPAWN(g_saulKadaRuinsEvent2DWojigairon),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 250, 1024, -380, -1016),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 250, -3166, 417, 512),

    SCENE_AT_CUE(2, 0),
    SCENE_STAGE_FOG,
    SCENE_CAMERA_ANGLE(1516, -384, -508),
    SCENE_FOCUS_AT(-1704, -320, 1780),

    SCENE_AT_CUE(3, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 10, -1704, -188, 1780),

    SCENE_AT_CUE(5, 0),
    SCENE_CAMERA_ANGLE(1140, -220, -1272),
    SCENE_FOCUS_AT(-3744, 128, 1072),
    SCENE_GLIDE_ANGLE(GLIDE_SPEED_UP, 15, 1144, -104, -1272),

    SCENE_AT_CUE(6, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 40, 1232, -276, -992),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 40, -3744, 128, 1184),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_saul_kada_ruins_event_2d_scripts[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsEvent2DCameraScript, sizeof(g_saulKadaRuinsEvent2DCameraScript)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsEvent2DCameraScript, sizeof(g_saulKadaRuinsEvent2DCameraScript)},
    {0},
};
