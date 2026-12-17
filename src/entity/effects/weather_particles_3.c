#include "entity.h"
#include "random.h"
#include "scalar_types.h"
#include "weather_particles.h"

/* 0x800E820C */
void WeatherParticles_RemoveOffscreenParticles(Model *self)
{
    WeatherParticlesWork *work = WEATHER_PARTICLES_WORK(self);
    uint32_t *particle;
    int x;
    int y;
    int depth;
    short i;
    if (work->spawnTimer == 0) {
        i = 31;
        do {
            if (((work->activeMask >> i) & 1) != 0) {
                particle = &work->packedParticles[i];
                x = *(uint16_t *)particle & 0x1ff;
                y = *particle >> 9 & 0x1ff;
                depth = *particle >> 18 & 0x3ff;
                if ((uint16_t)(depth - 100) > 924 || (uint16_t)(y - 20) > 240 || (uint16_t)(x - 20) > 320) {
                    work->activeMask &= ~(1 << i);
                    work->spawnTimer = (uint16_t)NEXT_RANDOM2() % work->spawnInterval + work->spawnInterval;
                    if (work->activeMask == 0) {
                        self->step = 0;
                    }
                    return;
                }
            }
        } while (i-- != 0);
    } else {
        work->spawnTimer--;
    }
}
