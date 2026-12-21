#include "gpu_primitives.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800DB7EC */
ScreenRect g_subScreenVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB7F4 */
ScreenRect g_subScreenSavedVramRect[1] = {
    { 448, 0, 192, 256 },
};

/* 0x800DB7FC */
ScreenRect g_subScreenSavedVramStripRect[1] = {
    { 0, 240, 320, 16 },
};

/* 0x800E0948 */
ActorFunc **g_subScreenSavedActorTypes = 0;

/* 0x800E094C */
uint8_t g_subScreenSavedClearBackground = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_player_gameplay_core_5_data[] = {
    {"COMMON/GAME.BIN", &g_subScreenSavedActorTypes, sizeof(g_subScreenSavedActorTypes)},
    {"COMMON/GAME.BIN", &g_subScreenSavedClearBackground, sizeof(g_subScreenSavedClearBackground)},
    {"COMMON/GAME.BIN", &g_subScreenSavedVramRect, sizeof(g_subScreenSavedVramRect)},
    {"COMMON/GAME.BIN", &g_subScreenSavedVramStripRect, sizeof(g_subScreenSavedVramStripRect)},
    {"COMMON/GAME.BIN", &g_subScreenVramMoveRect, sizeof(g_subScreenVramMoveRect)},
    {0},
};
