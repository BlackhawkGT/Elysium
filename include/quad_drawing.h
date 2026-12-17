#ifndef MML2_QUAD_DRAWING_H
#define MML2_QUAD_DRAWING_H

#include "entity.h"
#include "stage_52_effects.h"

/* What several effect drawers keep in fast memory from 0x1F8000C0 while they build quads. It holds the corners to
   project, their screen positions, colors and depths. These functions reach it through a pointer to its start and
   also through fixed-address names for the same bytes. */
typedef struct QuadDrawing {
    PaddedShortVector corners[4]; /* 0x1F8000C0 */
    int rotatedX;                 /* 0x1F8000E0 - a vector turned by the quad's spin */
    int rotatedY;
    int rotatedZ;
    uint8_t _2c[0x24];
    uint32_t screenCorners[4]; /* 0x1F800110 - y in the high half */
    uint32_t midpoints[2];     /* 0x1F800120 - screen points halfway along two edges */
    uint8_t _68[0x10];
    Rgb4 colors[8]; /* 0x1F800138 */
    uint8_t _98[8];
    uint32_t cornerUvPairs[2]; /* 0x1F800160 - two corners' u | v << 8 per word */
    uint8_t _a8[0xC];
    int depth;        /* 0x1F800174 - the quad's ordering-table depth */
    uint32_t texture; /* 0x1F800178 - clut, then the texture page in the high half */
    /* The average screen y at 0x1F8001D6 and the two facing words at 0x1F8001E8 have their own names (game_globals.h). */
    uint8_t _bc[0x74];
    int cornerDepths[4]; /* 0x1F8001F0 */
} QuadDrawing;

#define quadDrawing (*(QuadDrawing *)FAST_MEMORY(0x1F8000C0))

/* The same fast memory read as plain scalars. */
#define screenCornerX(index) (*(int16_t *)FAST_MEMORY(0x1F800110 + (index) * 4))
#define screenCornerXUnsigned(index) (*(uint16_t *)FAST_MEMORY(0x1F800110 + (index) * 4))
#define screenCornerY(index) (*(int16_t *)FAST_MEMORY(0x1F800112 + (index) * 4))
#define screenCornerYUnsigned(index) (*(uint16_t *)FAST_MEMORY(0x1F800112 + (index) * 4))
#define midpointX(index) (*(int16_t *)FAST_MEMORY(0x1F800120 + (index) * 4))
#define midpointY(index) (*(int16_t *)FAST_MEMORY(0x1F800122 + (index) * 4))

#endif
