#ifndef MML2_SHADOW_QUEUE_H
#define MML2_SHADOW_QUEUE_H
#include "scalar_types.h"
typedef struct QueuedShadow {
    short radiusAndShape;
    short height;
    short x;
    short y;
    short z;
    short angle;
} QueuedShadow;
#define g_queuedShadowsEnd (*(QueuedShadow **)FAST_MEMORY_POINTER(0x1F800070))
#endif
