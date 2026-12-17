#include "scalar_types.h"
#include "state_tables.h"

/* 0x80103430 */
uint8_t g_glydeTankTurnRates[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

/* 0x80103440 */
int16_t g_unusedGlydeTankHalfwords[6] = { 2304, -1792, 768, 256, 2816, 1280 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_tank_4_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTankTurnRates, sizeof(g_glydeTankTurnRates)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTankTurnRates, sizeof(g_glydeTankTurnRates)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTankTurnRates, sizeof(g_glydeTankTurnRates)},
    {0},
};
