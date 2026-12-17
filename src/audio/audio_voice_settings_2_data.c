#include "scalar_types.h"
#include "state_tables.h"

/* 0x8006AC54 */
int32_t g_semitoneUpRatios[12] = {
    65536, 69433, 73562, 77936, 82570, 87481, 92682, 98193, 104032, 110218, 116772, 123715,
};

/* 0x8006AC84 */
int32_t g_semitoneDownRatios[12] = {
    65536, 61858, 58386, 55109, 52016, 49097, 46341, 43740, 41285, 38965, 36781, 34716,
};
