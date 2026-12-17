#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FDC84 */
uint32_t g_glydeCarVoiceRoll = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_calinca_tundra_3_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarVoiceRoll, sizeof(g_glydeCarVoiceRoll)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarVoiceRoll, sizeof(g_glydeCarVoiceRoll)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarVoiceRoll, sizeof(g_glydeCarVoiceRoll)},
    {0},
};
