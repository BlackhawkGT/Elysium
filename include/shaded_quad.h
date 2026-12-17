#ifndef MML2_SHADED_QUAD_H
#define MML2_SHADED_QUAD_H

#include "scalar_types.h"

typedef struct ShadedQuad {
    uint32_t tag, c0, xy0, c1, xy1, c2, xy2, c3, xy3;
} ShadedQuad;

#endif
