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
