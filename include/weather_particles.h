#ifndef MML2_WEATHER_PARTICLES_H
#define MML2_WEATHER_PARTICLES_H

#include "entity.h"
#include "scalar_types.h"

/* The screen weather's data, starting at the spawn settings. It holds the spawn interval in frames, the set of
   particles in use, 32 packed positions and depths, and the spawn timer. */
typedef struct WeatherParticlesWork {
    signed char spawnSettings[3];
    uint8_t spawnInterval;
    EntityPositionData position;
    EntityPosition previousPosition;
    uint32_t activeMask;
    uint32_t packedParticles[32];
    uint8_t spawnTimer;
} WeatherParticlesWork;
#define WEATHER_PARTICLES_WORK(e) ((WeatherParticlesWork *)&(e)->spawn)

void WeatherParticles_RandomizeScreenPoint(ShortVector *screenPoint, short depthStep);
void WeatherParticles_DrawScreenSprite(ShortVector *particle);
void WeatherParticles_AddScreenParticles(Model *self);
void WeatherParticles_AddParticlesUntilFull(Model *self);

#endif
