#include "scalar_types.h"
#include "state_tables.h"

/* 0x8010717C */
uint16_t g_beamStripUVs[24] = {
    128, 191, 128, 160, 159, 191, 159, 160, 159, 160, 159, 191,
    128, 160, 128, 191, 128, 191, 128, 160, 159, 191, 159, 160,
};

/* 0x801071AC */
int16_t g_beamStripHeights[2] = {
    16,
    -16,
};
