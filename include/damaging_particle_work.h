#ifndef MML2_DAMAGING_PARTICLE_WORK_H
#define MML2_DAMAGING_PARTICLE_WORK_H

#include "entity.h"
#include "hit_record.h"

typedef struct DamagingParticle {
    uint8_t state, textureU, size, shade;
    HitRecord hit;
    ShortVector position;
    int16_t heading, verticalSpeed, forwardSpeed;
} DamagingParticle;

typedef struct DamagingParticleWork {
    DamagingParticle particles[3];
    uint8_t activeCount;
    uint8_t unused[31];
} DamagingParticleWork;

#endif
