#ifndef MML2_SERA_PARTICLE_WORK_H
#define MML2_SERA_PARTICLE_WORK_H

#include "scalar_types.h"

typedef struct SeraParticleWork {
    int16_t timeLeft;
    int16_t particleSetting;
    int16_t angles[32];
    uint8_t radii[32];
    signed char lengths[32];
    struct EntityBody *owner;
} SeraParticleWork;

struct Model;
typedef void (*SeraParticleFunc)(struct Model *self, SeraParticleWork *data);

#endif
