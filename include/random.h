#ifndef MML2_RANDOM_H
#define MML2_RANDOM_H

#include "scalar_types.h"

#define g_randomSeed (*(uint32_t *)FAST_MEMORY(0x1F800000))
#define RANDOM_SEED_XOR 0x873ca9e5
#define NEXT_RANDOM_SEED(seed) ((((unsigned int)(seed) >> 31) + (seed) * 2 + 1) ^ RANDOM_SEED_XOR)
/* The same step with its terms in the other order, as some functions write it. */
#define NEXT_RANDOM_SEED2(seed) (((seed) * 2 + ((unsigned int)(seed) >> 31) + 1) ^ RANDOM_SEED_XOR)

#define NEXT_RANDOM() (g_randomSeed = NEXT_RANDOM_SEED(g_randomSeed))
#define NEXT_RANDOM2() (g_randomSeed = NEXT_RANDOM_SEED2(g_randomSeed))

#endif
