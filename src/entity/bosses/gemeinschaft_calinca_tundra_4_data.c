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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_calinca_tundra_4_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftBreakSpots, sizeof(g_gemeinschaftBreakSpots)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftDamageThresholds, sizeof(g_gemeinschaftDamageThresholds)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedGemeinschaftBytes, sizeof(g_unusedGemeinschaftBytes)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftBreakSpots, sizeof(g_gemeinschaftBreakSpots)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftDamageThresholds, sizeof(g_gemeinschaftDamageThresholds)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedGemeinschaftBytes, sizeof(g_unusedGemeinschaftBytes)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftBreakSpots, sizeof(g_gemeinschaftBreakSpots)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftDamageThresholds, sizeof(g_gemeinschaftDamageThresholds)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedGemeinschaftBytes, sizeof(g_unusedGemeinschaftBytes)},
    {0},
};
