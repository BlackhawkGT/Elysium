#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FDA04 */
int16_t g_calincaTrainStopTimes[6] = {
    750, 600, 450, 600, 450, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_calinca_train_calinca_tundra_4_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_calincaTrainStopTimes, sizeof(g_calincaTrainStopTimes)},
    {"DAT/ST0E02T.BIN", (void *)&g_calincaTrainStopTimes, sizeof(g_calincaTrainStopTimes)},
    {"DAT/ST0ET.BIN", (void *)&g_calincaTrainStopTimes, sizeof(g_calincaTrainStopTimes)},
    {0},
};
