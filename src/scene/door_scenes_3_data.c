#include "game_functions.h"
#include "game_globals.h"
#include "scene_camera_data.h"
#include "scene_script.h"
#include "state_tables.h"
#include "door_scenes.h"
#include "scalar_types.h"

extern SceneWord g_eventScene14CameraScript0[];
extern SceneWord g_eventScene14CameraScript1[];
extern SceneWord g_eventScene14CameraScript2[];
extern SceneWord g_eventScene14CameraScript3[];

/* 0x800F0BDC in DAT/ST58T.BIN */
/* 0x800F15F0 in DAT/ST0BT.BIN */
SceneWord *g_eventScene14Timelines[4] = {
    g_eventScene14CameraScript0,
    g_eventScene14CameraScript1,
    g_eventScene14CameraScript2,
    g_eventScene14CameraScript3,
};

/* 0x80101388 in DAT/ST0FT.BIN */
uintptr_t g_areaDoorSceneCameraScript[1] = {
    SCENE_END,
};

/* 0x801013F8 in DAT/ST0FT.BIN */
AreaTransitionDoorMotion g_areaTransitionDoorMotions[3] = {
    { 128, 0 },
    { 160, 0 },
    { 256, 0 },
};
