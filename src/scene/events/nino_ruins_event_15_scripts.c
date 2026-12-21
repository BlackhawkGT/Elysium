#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_ninoRuinsEvent15Klaymoor[];

/* 0x800FA5A8 in DAT/ST3501T.BIN */
SceneWord g_ninoRuinsEvent15CameraScript[] = {
    SCENE_AT_FRAME(0),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoRuinsEvent15Klaymoor),
    SCENE_FOCUS_AT(-240, -72, -1866),
    SCENE_CAMERA_ANGLE(2620, 16, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-80, -80, 2716),
    SCENE_CAMERA_ANGLE(3900, 80, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(48, -96, -1320),
    SCENE_CAMERA_ANGLE(1900, 48, 704),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(64, -208, -1816),
    SCENE_CAMERA_ANGLE(1884, 4016, 704),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(0, -192, -1572),
    SCENE_CAMERA_ANGLE(2048, 128, 704),
    SCENE_END,
};
