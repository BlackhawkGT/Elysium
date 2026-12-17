#ifndef MML2_MAIN_DISC_SEGMENT_H
#define MML2_MAIN_DISC_SEGMENT_H

#include "main_disc.h"

extern const MainDiscSegment g_commonDiscSegments[];

const MainDiscSegment *GetDiscSegment(uint32_t clip);

#endif
