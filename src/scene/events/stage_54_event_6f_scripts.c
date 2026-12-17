#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_stage54Event6FSpawn1[];
extern EntitySpawn g_stage54Event6FSpawn2[];
extern EntitySpawn g_stage54Event6FSpawn3[];
extern EntitySpawn g_stage54Event6FSpawn4[];
extern EntitySpawn g_stage54Event6FSpawn5[];
extern EntitySpawn g_stage54Event6FSpawn6[];
extern EntitySpawn g_stage54Event6FSpawn7[];
extern EntitySpawn g_stage54Event6FSpawn8[];
extern EntitySpawn g_stage54Event6FSpawn9[];
extern EntitySpawn g_stage54Event6FSpawn10[];
extern EntitySpawn g_stage54Event6FSpawn11[];
extern EntitySpawn g_stage54Event6FSpawn12[];
extern EntitySpawn g_stage54Event6FSpawn13[];
extern EntitySpawn g_stage54Event6FSpawn14[];

/* 0x800F625C */
SceneWord g_stage54Event6FCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_AT(-276, -704, 152),
    SCENE_CAMERA_AT(720, -828, -1084),
    SCENE_SPAWN(g_stage54Event6FSpawn1),
    SCENE_SPAWN(g_stage54Event6FSpawn2),

    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 300, -276, -1764, 152),

    SCENE_AT_CUE(2, 0),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_AT(4673, -1488, -4594),
    SCENE_CAMERA_ANGLE(3568, 0, 704),

    SCENE_AT_PART(1, 0),

    SCENE_AT_CUE(0, 0),
    SCENE_FOCUS_AT(512, -384, -80),
    SCENE_CAMERA_ANGLE(0, -112, 704),
    SCENE_SPAWN(g_stage54Event6FSpawn3),
    SCENE_SPAWN(g_stage54Event6FSpawn4),
    SCENE_SPAWN(g_stage54Event6FSpawn5),
    SCENE_SPAWN(g_stage54Event6FSpawn6),
    SCENE_SPAWN(g_stage54Event6FSpawn7),
    SCENE_SPAWN(g_stage54Event6FSpawn8),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(512, -384, -80),
    SCENE_CAMERA_ANGLE(0, -112, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 170, 512, -200, -80),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 170, 0, -48, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(429, -144, -850),
    SCENE_CAMERA_ANGLE(2336, -48, 704),

    SCENE_AT_CUE(4, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 135, 294, -144, -796),

    SCENE_AT_PART(2, 0),

    SCENE_AT_CUE(0, 0),
    SCENE_FOCUS_AT(0, -736, -1184),
    SCENE_CAMERA_ANGLE(0, 0, 0),
    SCENE_SPAWN(g_stage54Event6FSpawn9),
    SCENE_SPAWN(g_stage54Event6FSpawn10),
    SCENE_SPAWN(g_stage54Event6FSpawn11),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 150, 0, -136, -1184),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(0, -130, -768),
    SCENE_CAMERA_ANGLE(0, 16, 0),

    SCENE_AT_CUE(4, 0),

    SCENE_AT_CUE(5, 5),
    SCENE_MAP_SCALE(2),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 11, 0, -130, -710),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(0, -57, -1102),
    SCENE_CAMERA_ANGLE(0, 4046, 48),
    SCENE_SPAWN(g_stage54Event6FSpawn12),
    SCENE_SPAWN(g_stage54Event6FSpawn13),
    SCENE_SPAWN(g_stage54Event6FSpawn14),

    SCENE_AT_CUE(7, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 135, 294, 3550, 48),

    SCENE_AT_CUE(8, 0),

    SCENE_AT_CUE(9, 0),
    SCENE_END,
};
