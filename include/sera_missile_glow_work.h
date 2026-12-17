#ifndef MML2_SERA_MISSILE_GLOW_WORK_H
#define MML2_SERA_MISSILE_GLOW_WORK_H

#include "scalar_types.h"

typedef struct SeraMissileGlowWork {
    uint16_t timeLeft;
    uint16_t particleSetting;
    uint16_t angles[24];
    signed char lifetimes[24];
    uint8_t radii[24];
    signed char sizes[24];
    struct EntityBody *owner;
} SeraMissileGlowWork;

struct Model;
typedef void (*SeraMissileGlowFunc)(struct Model *self, SeraMissileGlowWork *data);

#endif
