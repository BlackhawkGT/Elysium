#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_calincaRuinsEvent48Area7Entity[];
extern EntitySpawn g_calincaRuinsEvent48Area9Entity[];

/* 0x800FF10C */
SceneWord g_calincaRuinsEvent48Area7CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(54, -769, 226),
    SCENE_CAMERA_ANGLE(2396, 170, 1322),
    SCENE_SPAWN(g_calincaRuinsEvent48Area7Entity),
    SCENE_END,
};

/* 0x800FF13C */
SceneWord g_calincaRuinsEvent48Area9CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(449, -1487, -1230),
    SCENE_CAMERA_ANGLE(3877, 540, 156),
    SCENE_SPAWN(g_calincaRuinsEvent48Area9Entity),
    SCENE_END,
};
