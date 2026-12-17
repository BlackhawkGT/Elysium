#ifndef MML2_BOUNCING_DEBRIS_FUNCTIONS_H
#define MML2_BOUNCING_DEBRIS_FUNCTIONS_H

#include "entity.h"
#include "collision_shape.h"

extern CollisionShape g_bouncingDebrisCollisionShape;

typedef struct BouncingDebrisData {
    int16_t heading;
    uint8_t bounced;
    signed char fade;
    uint8_t unused[12];
} BouncingDebrisData;

#define BOUNCING_DEBRIS_DATA(e) ((BouncingDebrisData *)&(e)->data)

void BouncingDebris_Init(Model *self);
void BouncingDebris_TumbleAndFade(Model *self);

#endif
