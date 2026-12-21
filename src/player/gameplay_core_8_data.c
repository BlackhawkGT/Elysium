#include "gpu_primitives.h"
#include "state_tables.h"

/* 0x800DB804 */
ScreenRect g_diggerTestVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB80C */
ScreenRect g_diggerTestSavedVramRect = { 320, 0, 256, 240 };

/* 0x800DB814 */
ScreenRect g_diggerTestSavedVramStripRect = { 576, 0, 64, 240 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_player_gameplay_core_8_data[] = {
    {"COMMON/GAME.BIN", &g_diggerTestSavedVramRect, sizeof(g_diggerTestSavedVramRect)},
    {"COMMON/GAME.BIN", &g_diggerTestSavedVramStripRect, sizeof(g_diggerTestSavedVramStripRect)},
    {"COMMON/GAME.BIN", &g_diggerTestVramMoveRect, sizeof(g_diggerTestVramMoveRect)},
    {0},
};
