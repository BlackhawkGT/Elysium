#ifndef MML2_SCENE_CAMERA_DATA_H
#define MML2_SCENE_CAMERA_DATA_H

#include "scalar_types.h"

typedef struct CameraView {
    int16_t height;
    int16_t distance;
    int16_t yaw;
    int16_t pitch;
    int16_t roll;
} CameraView;

#endif
