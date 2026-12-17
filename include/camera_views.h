#ifndef MML2_CAMERA_VIEWS_H
#define MML2_CAMERA_VIEWS_H

#include "camera.h"

typedef union CameraStateWords {
    Camera object;
    struct {
        uint8_t state;
        uint8_t unusedStateByte;
        uint16_t unusedBlendByteAndBlendMode;
        uint32_t modeWord;
        uint32_t blendFramesWord;
    } initialization;
} CameraStateWords;

#define CAMERA_STATE_DATA(camera) ((CameraStateWords *)(camera))

#endif
