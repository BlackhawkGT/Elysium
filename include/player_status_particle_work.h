#ifndef MML2_PLAYER_STATUS_PARTICLE_WORK_H
#define MML2_PLAYER_STATUS_PARTICLE_WORK_H

#include "scalar_types.h"

typedef struct PlayerStatusParticleWork {
    int16_t bodySet;
    int16_t count;
    int16_t soundTimer;
    int16_t unused;
    struct {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t timeLeft;
    } particles[12];
} PlayerStatusParticleWork;

struct Model;
typedef void (*PlayerStatusParticleFunc)(struct Model *self, PlayerStatusParticleWork *data);

#endif
