#include <stdint.h>

#include <INLINE_C.H>

#include "data_flutter_fire_motion.h"
#include "position_math_functions.h"

extern int16_t rsin_tbl[1025];

/* 0x80073B40 - 4096 times the square root of i / 64, for i from 64 to 255, rounded down */
int16_t SQRT[192] = {
    4096, 4127, 4159, 4190, 4222, 4252, 4283, 4314, 4344, 4374, 4404, 4434, 4463, 4492, 4521, 4550, 4579, 4608,
    4636, 4664, 4692, 4720, 4748, 4775, 4802, 4830, 4857, 4884, 4910, 4937, 4964, 4990, 5016, 5042, 5068, 5094,
    5120, 5145, 5170, 5196, 5221, 5246, 5271, 5296, 5320, 5345, 5369, 5394, 5418, 5442, 5466, 5490, 5514, 5538,
    5561, 5585, 5608, 5632, 5655, 5678, 5701, 5724, 5747, 5769, 5792, 5815, 5837, 5860, 5882, 5904, 5926, 5948,
    5970, 5992, 6014, 6036, 6058, 6079, 6101, 6122, 6144, 6165, 6186, 6207, 6228, 6249, 6270, 6291, 6312, 6333,
    6353, 6374, 6394, 6415, 6435, 6456, 6476, 6496, 6516, 6536, 6556, 6576, 6596, 6616, 6636, 6656, 6675, 6695,
    6714, 6734, 6753, 6773, 6792, 6811, 6830, 6850, 6869, 6888, 6907, 6926, 6945, 6963, 6982, 7001, 7020, 7038,
    7057, 7075, 7094, 7112, 7131, 7149, 7168, 7186, 7204, 7222, 7240, 7258, 7276, 7294, 7312, 7330, 7348, 7366,
    7384, 7401, 7419, 7437, 7454, 7472, 7489, 7507, 7524, 7542, 7559, 7576, 7594, 7611, 7628, 7645, 7662, 7680,
    7697, 7714, 7731, 7747, 7764, 7781, 7798, 7815, 7832, 7848, 7865, 7882, 7898, 7915, 7931, 7948, 7964, 7981,
    7997, 8014, 8030, 8046, 8062, 8079, 8095, 8111, 8127, 8143, 8159, 8175,
};

/* 0x8005EDA8. The square root, rounded down. Only the top eight or nine bits of the value count, so the result is
   exact below 256, exact or one low below 65536, and up to about 0.6% low above that. It is never high. 0 and -1
   give 0.
   Other negative values pick from the 320 halfwords below the table, the end of the sine table on the PS1, which this
   reads in their place, so they give the same meaningless results as the original. */
long SquareRoot0(long argument)
{
    /* The PS1's long is 32 bits; the shifts and wraparound below depend on that. */
    int32_t value = (int32_t)argument;
    int leadingBits;
    int evenBits;
    int rootShift;
    int index;
    int root;

    /* The geometry chip counts the bits from the top that equal the sign bit, 32 for 0 and -1. */
    gte_ldlzc(value);
    gte_stlzc(&leadingBits);
    if (leadingBits == 32) {
        return 0;
    }
    evenBits = leadingBits & ~1;
    rootShift = (31 - evenBits) >> 1;
    if (evenBits >= 24) {
        index = (int)((uint32_t)value << (evenBits - 24));
    } else {
        index = value >> (24 - evenBits);
    }
    index -= 64;
    if (index < 0) {
        /* The sine table starts 1040 halfwords below this one. */
        root = rsin_tbl[1040 + index];
    } else {
        root = SQRT[index];
    }
    return (int32_t)(((uint32_t)root << rootShift) >> 12);
}

/* 0x80073CD4 - 4096 / sqrt(n / 64) rounded down, for n from 64 to 255 */
const int16_t g_inverseSquareRootTable[192] = {
    4096, 4064, 4033, 4003, 3973, 3944, 3916, 3888, 3861, 3835, 3809, 3783, 3758, 3734, 3710, 3686, 3663, 3640,
    3618, 3596, 3575, 3554, 3533, 3513, 3493, 3473, 3454, 3435, 3416, 3397, 3379, 3361, 3344, 3327, 3310, 3293,
    3276, 3260, 3244, 3228, 3213, 3197, 3182, 3167, 3153, 3138, 3124, 3110, 3096, 3082, 3069, 3055, 3042, 3029,
    3016, 3003, 2991, 2978, 2966, 2954, 2942, 2930, 2919, 2907, 2896, 2885, 2873, 2862, 2852, 2841, 2830, 2820,
    2809, 2799, 2789, 2779, 2769, 2759, 2749, 2740, 2730, 2721, 2711, 2702, 2693, 2684, 2675, 2666, 2657, 2649,
    2640, 2631, 2623, 2615, 2606, 2598, 2590, 2582, 2574, 2566, 2558, 2550, 2543, 2535, 2528, 2520, 2513, 2505,
    2498, 2491, 2484, 2477, 2469, 2462, 2456, 2449, 2442, 2435, 2428, 2422, 2415, 2409, 2402, 2396, 2389, 2383,
    2377, 2371, 2364, 2358, 2352, 2346, 2340, 2334, 2328, 2322, 2317, 2311, 2305, 2299, 2294, 2288, 2283, 2277,
    2272, 2266, 2261, 2255, 2250, 2245, 2239, 2234, 2229, 2224, 2219, 2214, 2209, 2204, 2199, 2194, 2189, 2184,
    2179, 2174, 2170, 2165, 2160, 2155, 2151, 2146, 2142, 2137, 2133, 2128, 2124, 2119, 2115, 2110, 2106, 2102,
    2097, 2093, 2089, 2084, 2080, 2076, 2072, 2068, 2064, 2060, 2056, 2052,
};

/* 0x8005EED8. Scales source to a length of 4096 into destination, which may be source itself, and returns the sum of
   the squares of source. Only the low 16 bits of each value count. */
long VectorNormal(VECTOR *source, VECTOR *destination)
{
    VECTOR squares, scaled;
    int32_t sum, zeros, shift, top, factor;

    gte_ldlvl(source);
    gte_sqr0();
    gte_stlvnl(&squares);
    /* The sum wraps at 32 bits whatever size long has, where the PS1's adds take an overflow exception */
    sum = (int32_t)((uint32_t)squares.x + (uint32_t)squares.y + (uint32_t)squares.z);
    gte_ldlzc(sum);
    gte_stlzc(&zeros);
    zeros &= ~1;
    /* A zero vector gives -1 here, which the PS1 takes as 31. */
    shift = ((31 - zeros) >> 1) & 31;
    if (zeros >= 24) {
        top = sum << (zeros - 24);
    } else {
        top = sum >> (24 - zeros);
    }
    /* A zero vector has no place in the table. The PS1 then reads the halfword 128 bytes before it (0x80073C54, in the
       square root table), which only reaches the chip's IR0, as the result is 0 anyway. */
    factor = top < 64 ? 0x1C6C : g_inverseSquareRootTable[top - 64];
    gte_lddp(factor);
    gte_ldlvl(source);
    gte_gpf0();
    gte_stlvnl(&scaled);
    destination->x = scaled.x >> shift;
    destination->y = scaled.y >> shift;
    destination->z = scaled.z >> shift;
    return sum;
}
