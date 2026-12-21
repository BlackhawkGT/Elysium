#include "collision_state.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E0A10 */
HudState g_hudState = { 0, 0, { 0 } };

/* 0x800E0A1C - Padding so the next variable starts on an 8-byte boundary */
uint32_t g_hudStatePadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_collision_data[] = {
    {"COMMON/GAME.BIN", &g_hudState, sizeof(g_hudState)},
    {0},
};
