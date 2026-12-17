#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F1534 in DAT/ST02T.BIN */
uint8_t g_ringSpikeLengthShifts[16] = {
    0, 2, 1, 3, 0, 4, 1, 3, 1, 2, 0, 3, 2, 4, 1, 3,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_gray_particles_2_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_ringSpikeLengthShifts, sizeof(g_ringSpikeLengthShifts)},
    {"DAT/ST03T.BIN", (void *)&g_ringSpikeLengthShifts, sizeof(g_ringSpikeLengthShifts)},
    {"DAT/ST1101T.BIN", (void *)&g_ringSpikeLengthShifts, sizeof(g_ringSpikeLengthShifts)},
    {"DAT/ST11T.BIN", (void *)&g_ringSpikeLengthShifts, sizeof(g_ringSpikeLengthShifts)},
    {"DAT/ST4BT.BIN", (void *)&g_ringSpikeLengthShifts, sizeof(g_ringSpikeLengthShifts)},
    {0},
};
