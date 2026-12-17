#ifndef MML2_AREA_ZONE_H
#define MML2_AREA_ZONE_H

#include "scalar_types.h"

/* Rectangles in map cells (512 units). Type 0 is entered inside the rectangle, any other type outside it; a negative
   type ends the list. */
typedef struct AreaZoneBounds {
    int32_t type;
    signed char x;
    signed char z;
    signed char w;
    signed char h;
} AreaZoneBounds;

#endif
