#ifndef MML2_FLICKERING_BARRIER_H
#define MML2_FLICKERING_BARRIER_H

#include "libgte.h"
#include "scalar_types.h"

typedef struct FlickeringBarrierData {
    int16_t cornerX;
    int16_t cornerY;
    int16_t cornerZ;
    uint8_t _06[2];
    int16_t width;
    int16_t columnWidth;
    uint8_t _0C[4];
} FlickeringBarrierData;

#define FLICKERING_BARRIER_DATA(model) ((FlickeringBarrierData *)&(model)->data)

/* What the flickering barrier keeps in fast memory. */
typedef struct FlickeringBarrierWork {
    SVECTOR corners[4];
    uint8_t _20[0x30];
    uint32_t screenCorners[4];
    uint8_t _60[0x54];
    int depth;
} FlickeringBarrierWork;

#define g_flickeringBarrierWork (*(FlickeringBarrierWork *)FAST_MEMORY(0x1F8000C0))

struct Model;
void FlickeringBarrier_Draw(struct Model *self);

#endif
