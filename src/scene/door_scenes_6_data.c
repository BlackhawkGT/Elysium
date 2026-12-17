#include "door_scenes.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "state_tables.h"

/* 0x80107E58 in DAT/ST1802T.BIN */
uintptr_t g_doorScene2CameraScript[1] = {
    SCENE_END,
};

/* 0x80107E7C in DAT/ST1802T.BIN */
PaddedShortVector g_doorScene2CameraViews[3] = {
    { 0, 2048, 768, 0 },
    { 160, 1760, 800, 0 },
    { 208, 2048, 800, 0 },
};

/* 0x80107EA0 in DAT/ST1802T.BIN */
signed char g_doorScene2Directions[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

/* 0x80107EA8 in DAT/ST1802T.BIN */
AreaTransitionDoorMotion g_doorScene2DoorMotions[2] = {
    { 128, 0 },
    { 160, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_6_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1802T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1802T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1802T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST22T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST22T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST22T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST22T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST40T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST40T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST40T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST40T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST48T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST48T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST48T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST48T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {"DAT/ST56T.BIN", (void *)&g_doorScene2CameraScript, sizeof(g_doorScene2CameraScript)},
    {"DAT/ST56T.BIN", (void *)&g_doorScene2CameraViews, sizeof(g_doorScene2CameraViews)},
    {"DAT/ST56T.BIN", (void *)&g_doorScene2Directions, sizeof(g_doorScene2Directions)},
    {"DAT/ST56T.BIN", (void *)&g_doorScene2DoorMotions, sizeof(g_doorScene2DoorMotions)},
    {0},
};
