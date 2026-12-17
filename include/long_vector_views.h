#ifndef MML2_LONG_VECTOR_VIEWS_H
#define MML2_LONG_VECTOR_VIEWS_H

#include "struct_copies.h"

typedef union LongVectorHalves {
    LongVector vector;
    struct {
        struct {
            uint16_t low;
            uint16_t high;
        } x, y, z, pad;
    } halves;
} LongVectorHalves;

#endif
