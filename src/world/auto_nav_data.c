#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E0C40 */
uint32_t g_autoNavBranches[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E0CC0 */
uint32_t g_autoNavRoute[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E0D40 */
uint32_t g_autoNavBestRoute[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E0DC0 */
int32_t g_autoNavBranchCount = 0;

/* 0x800E0DC4 */
int32_t g_autoNavRouteLength = 0;

/* 0x800E0DC8 */
int32_t g_autoNavBestRouteLength = 0;

/* 0x800E0DCC - Padding so the next variable starts on an 8-byte boundary */
uint32_t g_autoNavBestRouteLengthPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_auto_nav_data[] = {
    {"COMMON/GAME.BIN", &g_autoNavBestRoute, sizeof(g_autoNavBestRoute)},
    {"COMMON/GAME.BIN", &g_autoNavBestRouteLength, sizeof(g_autoNavBestRouteLength)},
    {"COMMON/GAME.BIN", &g_autoNavBranchCount, sizeof(g_autoNavBranchCount)},
    {"COMMON/GAME.BIN", &g_autoNavBranches, sizeof(g_autoNavBranches)},
    {"COMMON/GAME.BIN", &g_autoNavRoute, sizeof(g_autoNavRoute)},
    {"COMMON/GAME.BIN", &g_autoNavRouteLength, sizeof(g_autoNavRouteLength)},
    {0},
};
