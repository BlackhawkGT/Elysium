#ifndef MML2_BEAM_STRIP_H
#define MML2_BEAM_STRIP_H

#include "libgte.h"
#include "scalar_types.h"

/* What the beam between two units keeps in fast memory, from 0x1F8000C0. */
typedef struct BeamStripWork {
    SVECTOR corners[4]; /* 0x1F8000C0 */
    uint8_t _20[0x30];
    uint32_t screenCorners[4]; /* 0x1F800110 */
    uint8_t _60[0x54];
    int depth; /* 0x1F800174 */
} BeamStripWork;

#define g_beamStripWork (*(BeamStripWork *)FAST_MEMORY(0x1F8000C0))

#endif
