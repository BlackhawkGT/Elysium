#include "scalar_types.h"
#include "state_tables.h"

/* 0x801023C4 */
uint8_t g_glydesBaseTankAimTimes[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

/* 0x801023D4 */
int16_t g_unusedGlydesBaseTankHalfwords[6] = { 2304, -1792, 768, 256, 2816, 1280 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_tank_2_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseTankAimTimes, sizeof(g_glydesBaseTankAimTimes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseTankAimTimes, sizeof(g_glydesBaseTankAimTimes)},
    {0},
};
