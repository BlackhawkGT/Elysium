#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F1534 in DAT/ST02T.BIN */
uint8_t g_ringSpikeLengthShifts[16] = {
    0, 2, 1, 3, 0, 4, 1, 3, 1, 2, 0, 3, 2, 4, 1, 3,
};
