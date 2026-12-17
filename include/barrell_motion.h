#ifndef MML2_BARRELL_MOTION_H
#define MML2_BARRELL_MOTION_H

#include "event_scene.h"

typedef struct BarrellMotion {
    FaceMotion face;
    union {
        uint8_t indices[2];
        uint16_t pair;
    } cues;
    uint8_t _12[0x0E];
} BarrellMotion;

#endif
