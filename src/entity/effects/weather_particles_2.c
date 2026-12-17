#include "random.h"
#include "weather_particles.h"

/* 0x800ED810 */
void WeatherParticles_RandomizeScreenPoint(ShortVector *screenPoint, short depthStep)
{
    short random;

    if ((uint16_t)screenPoint->z > 1024) {
        FIWeatherParticleStarted(); /* frame interpolation */
        if (depthStep <= 0) {
            screenPoint->x = (uint16_t)NEXT_RANDOM2() % 360 - 180;
            screenPoint->y = (uint16_t)NEXT_RANDOM2() % 280;
            screenPoint->z &= 0x3ff;
            return;
        }
        random = NEXT_RANDOM2();
        if (random & 1) {
            screenPoint->x = (uint16_t)NEXT_RANDOM2() % 360 - 180;
            screenPoint->y = (uint16_t)NEXT_RANDOM2() % 280;
            screenPoint->z &= 0x3ff;
            return;
        }
        if (random & 0x10) {
            screenPoint->x = (uint16_t)NEXT_RANDOM2() % 360 - 180;
            screenPoint->y = (random & 0x40) ? 10 : 270;
        } else {
            screenPoint->x = (random & 0x40) ? -170 : 170;
            screenPoint->y = (uint16_t)NEXT_RANDOM2() % 280;
        }
        screenPoint->z = NEXT_RANDOM2() & 0x3ff;
    } else {
        if ((uint16_t)screenPoint->y > 280) {
            FIWeatherParticleStarted(); /* frame interpolation */
            screenPoint->x = (uint16_t)NEXT_RANDOM2() % 360 - 180;
            screenPoint->y = (uint16_t)NEXT_RANDOM2() % 280;
            screenPoint->z = (screenPoint->z + 1536) & 0x3ff;
            return;
        }
        if ((uint16_t)(screenPoint->x + 180) <= 360) {
            return;
        }
        FIWeatherParticleStarted(); /* frame interpolation */
        random = NEXT_RANDOM2();
        if (random & 7) {
            screenPoint->x = (screenPoint->x + 540) % 360 - 180;
            screenPoint->y = (random >> 3) % 280;
            return;
        }
        screenPoint->y = 10;
        screenPoint->z = NEXT_RANDOM2() & 0x3ff;
        screenPoint->x = (random >> 3) % 360 - 180;
    }
}
