#ifndef MML2_FRAME_COUNTER_H
#define MML2_FRAME_COUNTER_H

#include "scalar_types.h"

#define g_frameCounter (*(uint16_t *)FAST_MEMORY(0x1F800006))

#endif
