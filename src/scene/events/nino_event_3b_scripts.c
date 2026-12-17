#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoEvent3BSpawn1[];
extern EntitySpawn g_ninoEvent3BSpawn2[];
extern EntitySpawn g_ninoEvent3BSpawn3[];
extern EntitySpawn g_ninoEvent3BSpawn4[];
extern EntitySpawn g_ninoEvent3BSpawn5[];
extern EntitySpawn g_ninoEvent3BSpawn6[];
extern EntitySpawn g_ninoEvent3BSpawn7[];
extern EntitySpawn g_ninoEvent3BSpawn8[];
extern EntitySpawn g_ninoEvent3BSpawn9[];
extern EntitySpawn g_ninoEvent3BSpawn10[];
extern EntitySpawn g_ninoEvent3BSpawn11[];
extern EntitySpawn g_ninoEvent3BSpawn12[];
extern EntitySpawn g_ninoEvent3BSpawn13[];

/* 0x801085D0 in DAT/ST1802T.BIN */
SceneWord g_ninoEvent3BCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_ninoEvent3BSpawn1),
    SCENE_FOCUS_ON_ENTITY(0, -148, -279, 450),
    SCENE_CAMERA_ANGLE(3889, 3914, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoEvent3BSpawn2),
    SCENE_FOCUS_AT(1865, -2533, 3177),
    SCENE_CAMERA_ANGLE(1747, 3962, 326),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_ninoEvent3BSpawn3),
    SCENE_FOCUS_AT(-448, -3522, 163),
    SCENE_CAMERA_ANGLE(2945, 109, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 15, -526, -3552, 168),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 15, 2980, 3, 701),

    SCENE_AT_CUE(4, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 30, 749, -3808, 267),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 30, 2980, 3, 701),

    SCENE_AT_CUE(5, 0),
    SCENE_SPAWN(g_ninoEvent3BSpawn4),
    SCENE_FOCUS_AT(2683, -1285, 3556),
    SCENE_CAMERA_ANGLE(690, 3914, 326),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_ninoEvent3BSpawn5),
    SCENE_SPAWN(g_ninoEvent3BSpawn6),
    SCENE_SPAWN(g_ninoEvent3BSpawn7),
    SCENE_FOCUS_ON_ENTITY(0, -191, -100, 501),
    SCENE_CAMERA_ANGLE(3884, 4056, 690),

    SCENE_AT_CUE(6, 4),
    SCENE_SPAWN(g_ninoEvent3BSpawn8),

    SCENE_AT_CUE(6, 110),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 15, -86, -100, 243),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 15, 3884, 4047, 697),

    SCENE_AT_CUE(6, 125),
    SCENE_SPAWN(g_ninoEvent3BSpawn9),

    SCENE_AT_CUE(6, 132),
    SCENE_SPAWN(g_ninoEvent3BSpawn10),

    SCENE_AT_CUE(7, 0),
    SCENE_SPAWN(g_ninoEvent3BSpawn11),
    SCENE_FOCUS_AT(4221, -2309, 3511),
    SCENE_CAMERA_ANGLE(3570, 410, 326),

    SCENE_AT_CUE(8, 0),
    SCENE_SPAWN(g_ninoEvent3BSpawn12),
    SCENE_SPAWN(g_ninoEvent3BSpawn13),
    SCENE_FOCUS_AT(158, -3794, 323),
    SCENE_CAMERA_ANGLE(916, -42, 701),

    SCENE_AT_CUE(8, 80),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 45, 158, -3506, 323),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 45, 916, 179, 701),
    SCENE_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3b_scripts[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BCameraScript, sizeof(g_ninoEvent3BCameraScript)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BCameraScript, sizeof(g_ninoEvent3BCameraScript)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BCameraScript, sizeof(g_ninoEvent3BCameraScript)},
    {0},
};
