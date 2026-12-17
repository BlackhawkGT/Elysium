#ifndef MML2_WORK_POINT_H
#define MML2_WORK_POINT_H

#include "struct_copies.h"

#define g_workPoint (*(HeadingVector *)FAST_MEMORY(0x1F800120))
/* The x and y halves as one word. */
#define g_workPointWord (*(uint32_t *)FAST_MEMORY(0x1F800120))
#define g_workPoint2 (*(PaddedShortVector *)FAST_MEMORY(0x1F800128))
#define g_workVector (*(LongVector *)FAST_MEMORY(0x1F800160))
#define g_workDirection (*(LongVector *)FAST_MEMORY(0x1F800170))

#endif
