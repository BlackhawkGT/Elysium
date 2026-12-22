#include "gpu_primitives.h"
#include "map_page_menu.h"
#include "menu_data.h"
#include "scalar_types.h"
#include "sub_screen_page_data.h"

void RunMapPageMenu(SubScreenMenu *menu);
void SetAutoNavOptions(SubScreenMenu *menu);

/* 0x801E0FC8 - the map page's choices drawn at the top of the page */
MenuChoice g_mapPageChoices[5] = {
    { .data = { .header = { 4, 1, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 19, 38, 0x4000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 58, 0x5000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 78, 0x6000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 98, 0x7000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E1320 - the original stores this player pointer, but no code reads it */
uint8_t *g_mapPagePlayer = (uint8_t *)&g_player;

/* 0x801E1324 */
void (*g_mapPageSteps[6])(SubScreenMenu *menu) = {
    RunMapPageMenu, RunMapPageMenu, RunMapPageMenu, ViewCurrentLocation, SetAutoNavOptions, SetMiniMapDisplay,
};

/* 0x801E1218 - where each map's artwork sits in the map DAT file (offset in sectors, size in bytes) */
MapPageFileRange g_mapPageFileRanges[9] = {
    { 0, 69632 },   { 34, 69632 },  { 68, 2048 },   { 69, 69632 },  { 103, 69632 },
    { 137, 69632 }, { 171, 69632 }, { 205, 69632 }, { 239, 69632 },
};

/* 0x801E1260 */
signed char g_stageMapFiles[96] = {
    -1, -1, -1, -1, 8,  8,  8,  8,  0,  0,  0,  0,  0,  0,  0,  -1, 1,  1,  -1, -1, -1, 4,  4,  4,
    4,  4,  4,  4,  -1, 1,  8,  5,  5,  5,  5,  5,  3,  3,  -1, -1, -1, 6,  6,  6,  6,  -1, -1, -1,
    5,  5,  3,  -1, -1, -1, -1, -1, -1, -1, -1, 6,  6,  -1, -1, -1, 7,  -1, -1, -1, -1, -1, -1, 0,
    6,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 7,  -1, -1, -1, -1, -1, -1, 0,  0,  0,
};

/* 0x801E133C */
uint8_t g_mapPageNextSteps[4] = { 3, 4, 5, 2 };

/* 0x801E1340 - four strips, then where each one is saved */
ScreenRect g_mapPageVramCopies[8] = {
    { 0, 511, 64, 1 },   { 64, 511, 64, 1 },  { 128, 511, 64, 1 }, { 192, 511, 64, 1 },
    { 448, 252, 64, 1 }, { 448, 253, 64, 1 }, { 448, 254, 64, 1 }, { 448, 255, 64, 1 },
};

/* 0x801E1380 */
signed char g_minimapChoice = 0;

/* 0x801E1384 */
ArrowTriangle g_mapScrollArrows[4] = {
    { GPU_XY(192, 32), GPU_XY(187, 42), GPU_XY(197, 42) },
    { GPU_XY(192, 178), GPU_XY(187, 168), GPU_XY(197, 168) },
    { GPU_XY(84, 108), GPU_XY(94, 103), GPU_XY(94, 113) },
    { GPU_XY(304, 108), GPU_XY(294, 103), GPU_XY(294, 113) },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_map_page_data[] = {
    {"COMMON/SUBSCN.BIN", &g_mapPageChoices, sizeof(g_mapPageChoices)},
    {"COMMON/SUBSCN.BIN", &g_mapPageVramCopies, sizeof(g_mapPageVramCopies)},
    {"COMMON/SUBSCN.BIN", &g_minimapChoice, sizeof(g_minimapChoice)},
    {0},
};
