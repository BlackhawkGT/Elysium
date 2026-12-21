#include "scalar_types.h"
#include "state_tables.h"

/* 0x80103430 */
uint8_t g_glydeTankTurnRates[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

/* 0x80103440 */
int16_t g_unusedGlydeTankHalfwords[6] = { 2304, -1792, 768, 256, 2816, 1280 };
