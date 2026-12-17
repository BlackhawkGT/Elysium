#include "game_functions.h"
#include "handler_tables.h"
#include "sera_dash_spark_work.h"

void SeraDashSparks_Init(Model *self, SeraDashSparkWork *data);
void SeraDashSparks_SpiralWhileDashing(Model *self, SeraDashSparkWork *data);
void SeraDashSparks_FinishAfterDash(Model *self, SeraDashSparkWork *data);

/* 0x800FB420 */
SeraDashSparkFunc g_seraDashSparksStates[3] = {
    SeraDashSparks_Init,
    SeraDashSparks_SpiralWhileDashing,
    SeraDashSparks_FinishAfterDash,
};

/* JP 0x800FB42C; US 0x800FB450 */
uint8_t g_unusedSeraDashSparkBytes[4] = { 3, 6, 10, 13 };
