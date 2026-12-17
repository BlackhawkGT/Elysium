#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD678 */
uint16_t g_servbotExtraTumbleSpeeds[16] = {
    0, 8, 16, 24, 0, 8, 16, 24, 0, 8, 16, 24, 0, 8, 16, 24,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_calinca_tundra_6_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_servbotExtraTumbleSpeeds, sizeof(g_servbotExtraTumbleSpeeds)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotExtraTumbleSpeeds, sizeof(g_servbotExtraTumbleSpeeds)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotExtraTumbleSpeeds, sizeof(g_servbotExtraTumbleSpeeds)},
    {0},
};
