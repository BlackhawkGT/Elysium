#ifndef MML2_HIT_SPHERE_H
#define MML2_HIT_SPHERE_H
#include "hit_record.h"
typedef struct HitSphere {
    int16_t x, y, z;
    uint16_t shape;
    uint32_t attack;
    uint32_t id;
    int16_t lastX;
    int16_t lastZ;
} HitSphere;
uint32_t CombineHitSphereDamage(HitSphere *sphere, HitSphere *other, uint32_t attack);
#endif
