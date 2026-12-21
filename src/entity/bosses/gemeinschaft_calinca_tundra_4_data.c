#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD698 */
PaddedShortVector g_gemeinschaftBreakSpots[2] = {
    { 204, -495, 8, 0 },
    { -95, -708, -399, 0 },
};

/* 0x800FD6A8 */
uint8_t g_gemeinschaftDamageThresholds[8] = {
    5, 5, 4, 4, 3, 3, 0, 0,
};

/* 0x800FD6B0 - zero bytes nothing reads */
uint8_t g_unusedGemeinschaftBytes[24] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
