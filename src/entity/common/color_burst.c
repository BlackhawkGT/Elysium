#include "color_burst.h"
#include "effect_light.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include "ps1_libc.h"
#include <INLINE_C.H>

/* 0x800D8794 */
void AddFadingColorSprite(Unit *self, void *unused)
{
    uint32_t *packet;
    uint32_t brightness;
    uint32_t half;
    uint32_t size;
    uint32_t red, green, blue;
    uint32_t value;

    packet = g_nextEffectPacket;
    brightness = self->spawn.settings.spawnSetting4;
    size = (int32_t)((uint16_t)self->spawn.values.spawnValue * (12u - brightness)) >> 4;
    brightness *= 32;
    half = brightness >> 1;
    red = self->step * half >> 8;
    green = self->phase * half >> 8;
    blue = self->subPhase * half >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[3] = packet[9] = packet[15] = 0x22000000;
    packet[1] = packet[7] = value;
    memcpy(&value, &self->position, sizeof(value));
    packet[2] = packet[8] = packet[14] = value;
    packet[4] = packet[10] = packet[16] = 0x20000 | (uint16_t)self->position.z;
    packet[5] = ((size - 16) << 16) | size;
    packet[11] = ((size + 16) << 16) | size;
    packet[0] = packet[6] = packet[12] = 0x4000;
    packet[17] = (size - 16) << 16;
    red = self->step * brightness >> 8;
    green = self->phase * brightness >> 8;
    blue = self->subPhase * brightness >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[13] = value;
    packet += 18;
    g_nextEffectPacket = packet;
}

/* 0x800D8108 */
void DrawWorldTriangleUntilExpired(Unit *self, uint8_t *rays)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4) {
        DrawWorldTriangle(self, rays);
        --self->spawn.settings.spawnSetting4;
        return;
    }
    RemoveUnit(self);
}

/* 0x800D815C */
void DrawFadingSpriteUntilExpired(Unit *self, uint8_t *data)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4) {
        AddFadingColorSprite(self, data);
        --self->spawn.settings.spawnSetting4;
        return;
    }
    RemoveUnit(self);
}

/* 0x800D81B0 */
void DrawWorldTriangle(Unit *effect, uint8_t *rays)
{
    ModelPartMatrixCopy identity;
    uint32_t bright;
    uint32_t colorCode;
    uint32_t rh;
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
    corners[0] = *(SVECTOR *)&effect->position;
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
    bright = effect->spawn.settings.spawnSetting4;
    brightness = bright * 64 + 15;
    if (brightness > 0xff)
        brightness = 0xff;
    red = effect->step * brightness >> 8;
    green = effect->phase * brightness >> 8;
    blue = effect->subPhase * brightness >> 8;
    radius = (int)((uint16_t)effect->spawn.values.spawnValue * (12 - bright)) >> 4;
    packet = g_nextPacket;
    rh = radius >> 1;
    firstPacket = packet;
    glow = g_nextEffectPacket;
    colorCode = 0xf0000000;
    GPU_PACKET_FIELD(glow, EffectLight, color) = brightness | ((brightness << 8) | colorCode) | (brightness << 16);
    GPU_PACKET_FIELD(glow, EffectLight, outerColor) = 0x22000000;
    GPU_PACKET_FIELD(glow, EffectLight, x) = *(uint32_t *)&effect->position;
    GPU_PACKET_FIELD(glow, EffectLight, z) = 0x20000 | (uint16_t)effect->position.z;
    GPU_PACKET_FIELD(glow, EffectLight, arcShape) = 0x4000;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, outerColor) = 0x22000000;
    GPU_PACKET_FIELD(glow, EffectLight, innerSize) = rh << 16;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, color) =
        red | ((green << 8) | colorCode) | (blue << 16);
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, x) = *(uint32_t *)&effect->position;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, z) = 0x20000 | (uint16_t)effect->position.z;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, innerSize) = radius << 16;
    GPU_PACKET_FIELD(glow + GPU_PACKET_WORDS(EffectLight), EffectLight, arcShape) = 0x4000;
    glow += 2 * GPU_PACKET_WORDS(EffectLight);
    g_nextEffectPacket = glow;
    brightness >>= 1;
    red = effect->step * brightness >> 8;
    green = effect->phase * brightness >> 8;
    blue = effect->subPhase * brightness >> 8;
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
    packet[0] = PACKET_TAG(3 + packet, 2);
    packet += 3;
    corners[2].x = center.x;
    corners[2].y = center.y;
    corners[0].z = corners[1].z = corners[2].z = center.z;
    for (i = 0; i < 16; i++) {
        angle = 0x3f & rays[i];
        leftAngle = angle - 8 & 0x3f;
        rightAngle = angle + 8 & 0x3f;
        radius = (int)((uint16_t)effect->spawn.values.spawnValue * ((rays[i] >> 6) + 4) *
                       (8 - effect->spawn.settings.spawnSetting4)) >>
                 5;
        rh = radius >> 4;
        shift = 12 - g_mapScaleShift;
        corners[0].x = (rh * g_cosTable64[leftAngle] >> shift) + center.x;
        corners[0].y = (rh * g_sinTable64[leftAngle] >> shift) + center.y;
        corners[1].x = center.x + (radius * g_cosTable64[angle] >> shift);
        corners[1].y = center.y + (radius * g_sinTable64[angle] >> shift);
        gte_ldv3c(corners);
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
        gte_rtpt_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = brightness;
        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0;
        gte_stsxy3_g4(packet);
        corners[0].x = (rh * g_cosTable64[rightAngle] >> shift) + center.x;
        corners[0].y = (rh * g_sinTable64[rightAngle] >> shift) + center.y;
        gte_ldv0(&corners[0]);
        gte_rtps();
        packet[0] = PACKET_TAG(9 + packet, 8);
        gte_stsxy(packet + 8);
        packet += 9;
    }
    g_nextPacket = packet;
    depthRadius = rh;
    if (radius > depthRadius)
        depthRadius = radius;
    depth = (center.z - (depthRadius >> 1)) >> 2;
    if (depth < 1)
        depth = 1;
    glow = &g_orderingTable[depth];
    packet[-9] = *glow | 0x8000000;
    *glow = PACKET_ADDRESS(firstPacket);
}
