#include "state_tables.h"

/* 0x801013CC in DAT/ST0FT.BIN */
PaddedShortVector g_relativeCameraViews[3] = {
    { 0, 2048, 768, 0 },
    { 160, 1760, 800, 0 },
    { 208, 2048, 800, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_door_scenes_2_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST12T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST13T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST14T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST26T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST27T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST28T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST2DT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST2ET.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST2FT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST3001T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST30T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST31T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST3302T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST33T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST34T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST3501T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST35T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST36T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST37T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST38T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST41T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST42T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST43T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST44T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST45T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST4AT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST4CT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST4DT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST4ET.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST4FT.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST50T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST51T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST55T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {"DAT/ST58T.BIN", (void *)&g_relativeCameraViews, sizeof(g_relativeCameraViews)},
    {0},
};
