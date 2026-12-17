#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD7C4 */
int16_t g_glydeCarPart7DebrisSpeeds[8] = {
    768, 352, 832, 256, 896, 224, 928, 400,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarPart7DebrisSpeeds, sizeof(g_glydeCarPart7DebrisSpeeds)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarPart7DebrisSpeeds, sizeof(g_glydeCarPart7DebrisSpeeds)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarPart7DebrisSpeeds, sizeof(g_glydeCarPart7DebrisSpeeds)},
    {0},
};
