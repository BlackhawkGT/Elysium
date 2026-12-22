#include "effect_light.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include "state_tables.h"
#include <INLINE_C.H>

/* 0x800F72F0 */
void StarburstFlash_NinoRoof_DrawUntilExpired(Unit *self, uint8_t *rays)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4) {
        StarburstFlash_NinoRoof_DrawGlowRing(self, rays);
        --self->spawn.settings.spawnSetting4;
        return;
    }
    RemoveUnit(self);
}

/* 0x800F7344 */
void StarburstFlash_NinoRoof_DrawGlowRing(Unit *self, uint8_t *rays)
{
    ModelPartMatrixCopy identity;
    uint32_t timeLeft;
    uint32_t innerRadius;
    ScreenPoint screen;
    SVECTOR corners[3];
    VECTOR center;
    uint32_t *firstPacket;
    int gteFlag;
    uint32_t green;
    uint32_t red;
    uint32_t blue;
    uint32_t i;
    uint32_t *packet;
    uint32_t *glow;
    uint32_t brightness;
    uint32_t radius;
    int angle;
    int leftAngle;
    int rightAngle;
    int shift;
    int depth;
    uint32_t depthRadius;
    /* The copy takes the halfword after the position along as the vector's padding. */
    corners[0] = *(SVECTOR *)&self->position;
    corners[0].x <<= g_mapScaleShift;
    corners[0].y <<= g_mapScaleShift;
    corners[0].z <<= g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&corners[0]);
    gte_rt();
    gte_stlvnl(&center);
    if (center.z > g_pointDrawDistance * 4)
        return;
    if (center.z < 48)
        return;
    gte_rtps_b();
    gte_stflg(&gteFlag);
    if (gteFlag < 0)
        return;
    gte_stsxy(&screen);
    if ((uint16_t)(352 + screen.x) > 1024)
        return;
    if ((uint16_t)(screen.y + 136) > 1024)
        return;
    timeLeft = self->spawn.settings.spawnSetting4;
    brightness = timeLeft * 64 + 63;
    red = brightness * 192 >> 8;
    green = brightness * 192 >> 8;
    blue = brightness * 64 >> 8;
    radius = (int)((uint16_t)self->spawn.values.spawnValue * (9 - timeLeft)) >> 4;
    packet = g_nextPacket;
    innerRadius = radius >> 1;
    firstPacket = packet;
    glow = g_nextEffectPacket;
    GPU_PACKET_FIELD(glow, EffectLight, color) = brightness | 0xf0000000 | (brightness << 8) | (brightness << 16);
    GPU_PACKET_FIELD(glow, EffectLight, outerColor) = 0x22000000;
    GPU_PACKET_FIELD(glow, EffectLight, x) = *(uint32_t *)&self->position;
    GPU_PACKET_FIELD(glow, EffectLight, z) = 0x20000 | (uint16_t)self->position.z;
    GPU_PACKET_FIELD(glow, EffectLight, arcShape) = 0x4000;
    GPU_PACKET_FIELD(glow, EffectLight, innerSize) = innerRadius << 16;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, color) =
        red | 0xf0000000 | (green << 8) | (blue << 16);
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, outerColor) = 0x22000000;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, x) = *(uint32_t *)&self->position;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, z) = 0x20000 | (uint16_t)self->position.z;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, innerSize) = radius << 16;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, arcShape) = 0x4000;
    glow += 2 * GPU_PACKET_WORDS(EffectLight);
    g_nextEffectPacket = glow;
    brightness >>= 1;
    red = brightness * 192 >> 8;
    green = brightness * 192 >> 8;
    blue = brightness * 64 >> 8;
    brightness = red | (green << 8) | (blue << 16);
    identity.copy.v[0] = 4096;
    identity.copy.v[1] = 0;
    identity.copy.v[2] = 4096;
    identity.copy.v[3] = 0;
    identity.copy.v[4] = 4096;
    identity.copy.v[5] = 0;
    identity.copy.v[6] = 0;
    identity.copy.v[7] = 0;
    gte_SetRotMatrix(&identity.matrix);
    gte_SetTransMatrix(&identity.matrix);
    packet[1] = GPU_DRAW_MODE(0x20, 1, 0);
    packet[2] = 0;
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    for (i = 0; i < 16; i++) {
        angle = rays[i] & 0x3f;
        rightAngle = angle + 8 & 0x3f;
        leftAngle = angle - 8 & 0x3f;
        radius = (int)((uint16_t)self->spawn.values.spawnValue * ((rays[i] >> 6) + 4) *
                       (8 - self->spawn.settings.spawnSetting4)) >>
                 5;
        innerRadius = radius >> 4;
        shift = 12 - g_mapScaleShift;
        corners[0].x = (innerRadius * g_cosTable64[leftAngle] >> shift) + center.x;
        corners[0].y = (innerRadius * g_sinTable64[leftAngle] >> shift) + center.y;
        corners[1].x = center.x + (radius * g_cosTable64[angle] >> shift);
        corners[1].y = (radius * g_sinTable64[angle] >> shift) + center.y;
        corners[2].x = (innerRadius * g_cosTable64[angle] >> shift) + center.x;
        corners[2].y = (innerRadius * g_sinTable64[angle] >> shift) + center.y;
        corners[0].z = corners[1].z = corners[2].z = center.z;
        gte_ldv3c(corners);
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
        gte_rtpt_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = brightness;
        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0;
        gte_stsxy3_g4(packet);
        corners[0].x = (innerRadius * g_cosTable64[rightAngle] >> shift) + center.x;
        corners[0].y = (innerRadius * g_sinTable64[rightAngle] >> shift) + center.y;
        gte_ldv0(&corners[0]);
        gte_rtps();
        packet[0] = PACKET_TAG(packet + 9, 8);
        gte_stsxy(packet + 8);
        packet += 9;
    }
    g_nextPacket = packet;
    depthRadius = innerRadius;
    if (radius > depthRadius)
        depthRadius = radius;
    depth = (center.z - (depthRadius >> 1)) >> 2;
    if (depth < 1)
        depth = 1;
    glow = &g_orderingTable[depth];
    packet[-9] = *glow | 0x8000000;
    *glow = PACKET_ADDRESS(firstPacket);
}

/* 0x800F726C */
void StarburstFlash_NinoRoof_Init(Unit *self, uint8_t *data)
{
    uint32_t seed;
    uint32_t nextSeed;
    uint32_t i;
    i = 0;
    do {
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        nextSeed = NEXT_RANDOM_SEED2(seed);
        g_randomSeed = nextSeed;
        /* The low six bits come from the first random value. */
        data[i] = (seed & 0x3f) | ((nextSeed & 3) << 6);
        i++;
    } while (i < 16);
    self->spawn.settings.spawnSetting4 = 3;
    self->state++;
}

extern void (*g_starburstFlashNinoRoofStates[])(Unit *self, uint8_t *data);

/* 0x800F7230 */
void UpdateStarburstFlash_NinoRoof(Unit *self)
{
    g_starburstFlashNinoRoofStates[self->state](self, self->data.bytes);
}
