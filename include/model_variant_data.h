#ifndef MML2_MODEL_VARIANT_DATA_H
#define MML2_MODEL_VARIANT_DATA_H

#include "collision_shape.h"
#include "scalar_types.h"

typedef struct ModelShadow {
    uint8_t model;
    uint8_t shadowSize;
    int16_t shadowScale;
} ModelShadow;

extern ModelShadow g_townspersonSulphurBottomModels[4];
extern CollisionShape g_townspersonSulphurBottomCollisionShapes[4];

#endif
