#ifndef MML2_GEETZ_WINGTIP_TRAIL_WORK_H
#define MML2_GEETZ_WINGTIP_TRAIL_WORK_H

#include "scalar_types.h"

typedef struct GeetzWingtipPoint {
    struct {
        int16_t x;
        int16_t y;
        int16_t z;
    } position;
    int16_t removeTrail;
} GeetzWingtipPoint;
typedef struct GeetzWingtipTrailWork {
    int16_t count;
    int16_t head;
    int16_t x[26];
    int16_t y[26];
    int16_t z[26];
} GeetzWingtipTrailWork;

struct Model;
typedef void (*GeetzWingtipTrailFunc)(struct Model *self, GeetzWingtipTrailWork *trail);

#endif
