#ifndef MML2_PLAYER_STATUS_TRAIL_WORK_H
#define MML2_PLAYER_STATUS_TRAIL_WORK_H

#include "scalar_types.h"

typedef struct PlayerStatusTrailWork {
    int16_t count;
    int16_t head;
    uint16_t verticalStep;
    uint16_t heading;
    uint32_t pageUv;
    int32_t colorStep;
    uint16_t width;
    int16_t unused;
    int16_t x[16];
    int16_t y[16];
    int16_t z[16];
} PlayerStatusTrailWork;

struct Model;
typedef void (*PlayerStatusTrailFunc)(struct Model *self, PlayerStatusTrailWork *trail);

#endif
