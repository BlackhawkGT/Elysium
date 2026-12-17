#ifndef MML2_FADING_SPARK_LINE_H
#define MML2_FADING_SPARK_LINE_H

#include "libgte.h"
#include "scalar_types.h"

/* What the fading spark line keeps in fast memory, from 0x1F8000C0. */
typedef struct FadingSparkLineWork {
    SVECTOR head; /* 0x1F8000C0 */
    SVECTOR tail; /* 0x1F8000C8 */
    uint8_t _10[0x40];
    uint32_t screenHead; /* 0x1F800110 */
    uint32_t screenTail; /* 0x1F800114 */
    uint8_t _58[0x20];
    union {
        uint32_t word;
        uint8_t rgb[4];
    } color; /* 0x1F800138 */
    uint8_t _7C[0x38];
    int depth; /* 0x1F800174 */
} FadingSparkLineWork;

#define g_fadingSparkLineWork (*(FadingSparkLineWork *)FAST_MEMORY(0x1F8000C0))

#endif
