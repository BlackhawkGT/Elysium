#ifndef MML2_WOJIGAIRON_TRAIL_WORK_H
#define MML2_WOJIGAIRON_TRAIL_WORK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct WojigaironTrailPoint {
    ShortVector position;
    int16_t heading;
} WojigaironTrailPoint;

typedef struct WojigaironTrailWork {
    WojigaironTrailPoint points[8];
    int16_t verticalSpeeds[8];
    int16_t forwardSpeeds[8];
    uint16_t initialTextureOffset;
    uint8_t width, textureOffset;
    int16_t age;
    uint16_t timeLeft;
} WojigaironTrailWork;

#define WOJIGAIRON_TRAIL_WORK(e) ((WojigaironTrailWork *)&(e)->matrix)

void DrawScrollingSegmentTrail(SceneObject *self);

#endif
