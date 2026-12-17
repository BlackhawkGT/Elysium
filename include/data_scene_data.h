#ifndef MML2_DATA_SCENE_DATA_H
#define MML2_DATA_SCENE_DATA_H

#include "event_scene.h"
#include "scalar_types.h"

typedef struct DataSceneData {
    int16_t centerX;
    int16_t centerY;
    union {
        int16_t centerZ;
        struct {
            uint8_t _04;
            uint8_t waitTimer;
        } timing;
    } centerZData;
    uint8_t _06[2];
    int32_t radius;
    uint32_t animationFrame;
    FaceMotion face;
} DataSceneData;

#define DATA_DATA(e) ((DataSceneData *)&(e)->data)

#endif
