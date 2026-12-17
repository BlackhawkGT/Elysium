#ifndef MML2_AREA_CAMERA_H
#define MML2_AREA_CAMERA_H

#include "scalar_types.h"

typedef struct AreaCamera {
    uint8_t yawMode;
    uint8_t angleMode;
    uint16_t height;
    uint16_t distance;
    uint16_t yaw;
    uint16_t pitch;
    uint16_t roll;
} AreaCamera;

void InitializeAreaCamera(AreaCamera *setup);

#endif
