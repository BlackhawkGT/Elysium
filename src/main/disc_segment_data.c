#include "main_disc.h"
#include "state_tables.h"

#if MML2_REGION_JP
/* 0x8006942C */
const MainDiscSegment g_commonDiscSegments[6] = {
    { 0, 0, 0, { { 0, 0, 0 } } },      { 0, 0, 0, { { 0x80, 0, 160 } } }, { 0, 0, 0, { { 0x81, 0, 257 } } },
    { 0, 0, 0, { { 0x82, 0, 386 } } }, { 0, 0, 0, { { 0x83, 0, 355 } } }, { 0, 0, 0, { { 0x84, 0, 388 } } },
};
#else
/* 0x8006942C */
const MainDiscSegment g_commonDiscSegments[6] = {
    { 0, 0, 0, { { 0, 0, 0 } } },      { 0, 0, 0, { { 0x80, 0, 256 } } }, { 0, 0, 0, { { 0x81, 0, 289 } } },
    { 0, 0, 0, { { 0x82, 0, 386 } } }, { 0, 0, 0, { { 0x83, 0, 355 } } }, { 0, 0, 0, { { 0x84, 0, 388 } } },
};
#endif
