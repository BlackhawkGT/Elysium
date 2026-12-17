#ifndef MML2_STAGE_PALETTE_FADES_H
#define MML2_STAGE_PALETTE_FADES_H

#include "scalar_types.h"
#include "stage_tables.h"

/* A stage palette fade (g_stagePaletteFades[n]), with its keys and its own palette rows (0 = none). */
typedef struct StagePaletteFade {
    PaletteFadeKey *keys;
    uint16_t *rows;
} StagePaletteFade;

#endif
