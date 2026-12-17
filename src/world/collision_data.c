#include "collision_state.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E0A10 */
HudState g_hudState = { 0, 0, { 0 } };

/* 0x800E0A1C - Padding so the next variable starts on an 8-byte boundary */
uint32_t g_hudStatePadding = 0;
