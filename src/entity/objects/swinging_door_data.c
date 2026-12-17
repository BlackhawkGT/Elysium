#include "state_tables.h"

#if MML2_REGION_JP
/* 0x800DCB88 */
signed char g_swingingDoorSines[8] = {
    -1, 0, 1, 0, -1, 0, 4, -114,
};
#else
/* 0x800DCB88 */
signed char g_swingingDoorSines[8] = {
    -1, 0, 1, 0, -1, -109, 13, 10,
};
#endif
