#ifndef MML2_SINE_COSINE_TABLE_H
#define MML2_SINE_COSINE_TABLE_H

#include "scalar_types.h"

typedef struct {
    int16_t s;
    int16_t c;
} SinCosPair;

/* The sine table read as {sine, cosine} pairs. */
#define g_sinCosPairs (*(short(*)[][2])(void *)&rcossin_tbl)

#endif
