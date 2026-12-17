#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD9EC */
int16_t g_calincaTrainLapEndPauseTimes[6] = {
    750, 600, 450, 600, 450, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_calinca_train_calinca_tundra_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_calincaTrainLapEndPauseTimes, sizeof(g_calincaTrainLapEndPauseTimes)},
    {"DAT/ST0E02T.BIN", (void *)&g_calincaTrainLapEndPauseTimes, sizeof(g_calincaTrainLapEndPauseTimes)},
    {"DAT/ST0ET.BIN", (void *)&g_calincaTrainLapEndPauseTimes, sizeof(g_calincaTrainLapEndPauseTimes)},
    {0},
};
