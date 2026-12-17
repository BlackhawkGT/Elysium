#include "ps1_libc.h"
#include "entity.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "weather_particles.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "game_functions.h"
#include "camera.h"
#include "angles.h"
#include "entity_pool_updates.h"
#include "effect_functions.h"
#include "game_macros.h"
#include "state_tables.h"
#include "entity_dispatch.h"

extern ModelFunc g_weatherParticlesSteps[];

/* 0x800EDDBC */
void WeatherParticles_Init(Model *self)
{
    WeatherParticlesWork *work = WEATHER_PARTICLES_WORK(self);
    uint32_t seed;

    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if (work->spawnInterval == 0) {
        work->spawnInterval = 30;
    }
    seed = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = seed;
    work->spawnTimer = work->spawnInterval + (uint16_t)seed % work->spawnInterval;
    work->activeMask = 0;
    self->state = 1;
}

/* 0x800EDE64 */
void WeatherParticles_MoveAndDraw(Model *self)
{
    Camera *camera = &g_cameraState;
    ShortVector point;
    short relativeX;
    short relativeY;
    short relativeZ;
    int cosine;
    int sine;
    short forwardSpeed;
    short depthStep;
    uint32_t horizontalMotion;
    uint32_t verticalMotion;
    int horizontalStep;
    short verticalStep;
    short depthScale;
    short yawShift;
    short jitter;
    short particleIndex;
    int yawTurn;
    int pitchTurn;
    int depth;
    int pitchShift;
    uint32_t *packedPoint;
    WeatherParticlesWork *work = WEATHER_PARTICLES_WORK(self);

    sine = rcossin_tbl[(camera->rotation.angles.yaw & ANGLE_MASK) * 2];
    relativeX = work->spawnSettings[0] + (camera->previousPosition.x - camera->position.x);
    cosine = *(rcossin_tbl + (camera->rotation.angles.yaw & ANGLE_MASK) * 2 + 1);
    relativeZ = work->spawnSettings[2] + (camera->previousPosition.z - camera->position.z);
    horizontalMotion = (uint32_t)(relativeX * cosine - relativeZ * sine) >> 13;
    forwardSpeed = (relativeX * sine + relativeZ * cosine) >> 12;
    cosine = *(rcossin_tbl + (camera->rotation.angles.pitch & ANGLE_MASK) * 2 + 1);
    sine = rcossin_tbl[(camera->rotation.angles.pitch & ANGLE_MASK) * 2];
    relativeY = work->spawnSettings[1] + (camera->previousPosition.y - camera->position.y);
    verticalMotion = (uint32_t)(relativeY * cosine + forwardSpeed * sine) >> 12;
    depthStep = (-(relativeY * 2 * sine) + forwardSpeed * cosine) >> 12;
    yawTurn = rcossin_tbl[((camera->previousRotation.angles.yaw - camera->rotation.angles.yaw) & ANGLE_MASK) * 2];
    pitchTurn = rcossin_tbl[((camera->previousRotation.angles.pitch - camera->rotation.angles.pitch) & ANGLE_MASK) * 2];
    jitter = NEXT_RANDOM2();
    packedPoint = &work->packedParticles[32];
    particleIndex = 31;
    BeginFIWeather(self); /* frame interpolation */
    do {
        packedPoint--;
        if ((work->activeMask >> particleIndex) & 1) {
            point.x = (*packedPoint & 0x1ff) - 180;
            point.y = (*packedPoint >> 9) & 0x1ff;
            depth = (*packedPoint >> 18) & 0x3ff;
            horizontalStep = horizontalMotion - (point.x * depthStep >> 10) - 1;
            verticalStep = verticalMotion + ((180 - point.y) * depthStep >> 10);
            yawShift = (depth * yawTurn) >> 13;
            point.z = depth;
            depthScale = 2048 - depth;
            pitchShift = (-abs(yawShift) * sine - depth * pitchTurn) >> 12;
            horizontalStep += (jitter >> particleIndex) % 3;
            point.x += yawShift + ((short)horizontalStep * depthScale >> 11);
            point.y += pitchShift + (verticalStep * depthScale >> 11);
            point.z += depthStep;
            WeatherParticles_RandomizeScreenPoint(&point, depthStep);
            *packedPoint = ((point.z & 0x3ff) << 18) | ((point.y & 0x1ff) << 9) | ((point.x + 180) & 0x1ff);
            AddFIWeatherParticle(particleIndex, &point.x); /* frame interpolation */
            WeatherParticles_DrawScreenSprite(&point);
        }
    } while (--particleIndex != -1);
    EndFIWeather(); /* frame interpolation */
    g_weatherParticlesSteps[self->step](self);
}

/* 0x800E7880 */
void WeatherParticles_DrawScreenSprite(ShortVector *particle)
{
    POLY_FT4 *packet;
    uint32_t *depthList;
    short depth;
    short y;
    short x;
    short size;
    uint8_t brightness;

    if (particle->z >= 100) {
        packet = (*(POLY_FT4 **)&g_nextPacket)++;
        depth = particle->z;
        depthList = g_orderingTable + (depth >> 1);
        brightness = 64 + (depth >> 3);
        size = 1 + ((1024 - depth) >> 8);
        x = particle->x * (0xb4 + g_screenExtraWidth) / 0xb4 + 160; /* widescreen */
        y = particle->y - 20;
        packet->tag = 0x9000000 | *depthList;
        PRIM_RGBC(packet) = ((brightness << 16) | 0x2e000000) | (brightness << 8) | brightness;
        PRIM_UV(packet) = 0x7c502020;
        *(uint32_t *)&packet->u1 = 0x2f203f;
        *(uint32_t *)&packet->u2 = 0x3f20;
        *(uint32_t *)&packet->u3 = 0x3f3f;
        PRIM_XY(packet, 0) = y * 0x10000 | (uint16_t)x;
        PRIM_XY(packet, 1) = y * 0x10000 | (uint16_t)(x + size);
        PRIM_XY(packet, 2) = (uint32_t)(y + size) << 16 | (uint16_t)x;
        PRIM_XY(packet, 3) = (uint32_t)(y + size) << 16 | (uint16_t)(x + size);
        *depthList = PACKET_LINK(packet);
    }
}

/* 0x800E7E40 */
void WeatherParticles_AddScreenParticles(Model *self)
{
    WeatherParticlesWork *work = WEATHER_PARTICLES_WORK(self);
    uint16_t screenX;
    uint16_t screenY;
    uint16_t depth;
    short i;
    if (self->variant != 0) {
        i = 31;
        do {
            if (((work->activeMask >> i) & 1) == 0) {
                work->activeMask |= 1 << i;
                screenX = (uint16_t)NEXT_RANDOM2() % 360;
                screenY = (uint16_t)NEXT_RANDOM2() % 280;
                depth = (uint16_t)NEXT_RANDOM2() % 824 + 200;
                work->packedParticles[i] = (depth & 0x3ff) << 18 | (screenY & 0x1ff) << 9 | (screenX & 0x1ff);
            }
        } while (i-- != 0);
        work->spawnTimer = (uint16_t)NEXT_RANDOM2() % work->spawnInterval + work->spawnInterval;
        if (work->activeMask == 0xffffffff) {
            self->step = 2;
        }
    } else {
        self->step = 1;
    }
}

/* 0x800E8048 */
void WeatherParticles_AddParticlesUntilFull(Model *self)
{
    WeatherParticlesWork *work = WEATHER_PARTICLES_WORK(self);
    uint16_t screenX;
    uint16_t depth;
    short i;
    if (work->spawnTimer-- == 0) {
        i = 31;
        do {
            if (((work->activeMask >> i) & 1) == 0) {
                work->activeMask |= 1 << i;
                screenX = (uint16_t)NEXT_RANDOM2() % 360;
                depth = (uint16_t)NEXT_RANDOM2() % 824 + 200;
                work->packedParticles[i] = (depth & 0x3ff) << 18 | (screenX & 0x1ff);
                break;
            }
        } while (i-- != 0);
        work->spawnTimer = (uint16_t)NEXT_RANDOM2() % work->spawnInterval + work->spawnInterval;
        if (work->activeMask == 0xffffffff) {
            self->step = 2;
        }
    }
}

extern ModelFunc g_weatherParticlesStates[];

/* 0x800ED7D4 */
void UpdateWeatherParticles(Model *self)
{
    ENTITY_HANDLER(self, g_weatherParticlesStates, state)(self);
}
