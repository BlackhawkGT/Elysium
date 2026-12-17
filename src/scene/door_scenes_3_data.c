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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_3_data[] = {
    {"DAT/ST0BT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST0FT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST0FT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST12T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST12T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST12T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST13T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST13T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST13T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST14T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST14T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST14T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST26T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST26T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST26T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST27T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST27T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST27T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST28T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST28T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST2DT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST2DT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST2ET.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST2ET.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST2FT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST2FT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST2FT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST3001T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST3001T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST30T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST30T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST31T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST31T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST3302T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST3302T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST33T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST33T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST34T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST34T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST3501T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST3501T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST35T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST35T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST36T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST36T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST36T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST37T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST37T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST37T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST38T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST38T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST38T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST40T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST41T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST41T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST41T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST42T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST42T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST42T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST43T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST43T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST43T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST44T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST44T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST44T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST45T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST45T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST45T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST4AT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST4AT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST4CT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST4CT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST4CT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST4DT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST4DT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST4DT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST4ET.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST4ET.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST4ET.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST4FT.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST4FT.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST4FT.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST50T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST50T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST50T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST51T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST51T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST51T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST55T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST55T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST56T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {"DAT/ST58T.BIN", (void *)&g_areaDoorSceneCameraScript, sizeof(g_areaDoorSceneCameraScript)},
    {"DAT/ST58T.BIN", (void *)&g_areaTransitionDoorMotions, sizeof(g_areaTransitionDoorMotions)},
    {"DAT/ST58T.BIN", (void *)&g_eventScene14Timelines, sizeof(g_eventScene14Timelines)},
    {0},
};
