#include "angles.h"
#include "entity.h"
#include "explosion_flash.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "scene_packet_rendering.h"
#include "shoebafun_sparkle.h"
#include "sine_cosine_table.h"
#include "sky_effects.h"
#include "timed_unit_drawing.h"
#include <INLINE_C.H>
#include "effect_sprite.h"
#include "units.h"

/* 0x800FA9F8 */
void EnergyBallBurst_DrawBurst(Unit *self, EnergyBallBurstData *data)
{
    --data->timer;
    if (data->timer != 0) {
        DrawTundraQuadPair(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800FAA44 */
void EnergyBallBurst_DrawFade(Unit *self, EnergyBallBurstData *data)
{
    --data->timer;
    if (data->timer != 0) {
        DrawColoredFadeQuads(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800FAA90 */
void DrawTundraQuadPair(Unit *self, EnergyBallBurstData *data)
{
    uint32_t *packet;
    uint16_t textureLeft;
    uint16_t textureRight;
    int textureTop;
    int textureBottom;

    textureTop = 0xc0;
    textureBottom = textureTop + 0x1f;
    textureLeft = (8 - data->timer) << 5;
    textureRight = textureLeft + 0x1f;
    packet = g_nextEffectPacket;
    packet[1] = 0x2e606060;
    packet[11] = 0x2ec0c0c0;
    packet[2] = packet[12] = *(uint32_t *)&self->position;
    packet[4] = packet[14] = self->position.z;
    packet[3] = packet[13] = textureTop << 8 | 0x7e100000 | textureLeft;
    packet[5] = packet[15] = textureTop << 8 | 0x2f0000 | textureRight;
    packet[7] = packet[17] = textureBottom << 8 | textureLeft;
    packet[9] = packet[19] = textureBottom << 8 | textureRight;
    packet[6] = data->angle << 16 | (uint16_t)self->spawn.values.spawnValue;
    packet[16] = data->angle << 16 | (uint16_t)self->spawn.values.spawnValue * 3 >> 2;
    packet[18] = 0;
    packet[8] = 0;
    packet += 20;
    g_nextEffectPacket = packet;
}

/* 0x800F5BE4 */
void ShoebafunSparkle_Init(Unit *self, CounterUnitData *data)
{
    data->timer = 8;
    QueueFlashSprite(self, data);
    ++self->state;
}

/* 0x800F5C20 */
void ShoebafunSparkle_Rise(Unit *self, CounterUnitData *data)
{
    --data->timer;
    if ((short)data->timer != 0) {
        self->position.y -= 64;
        QueueFlashSprite(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800EECB4 */
void ExplosionFlash_DrawRays(Unit *self, uint8_t *rays)
{
    if (self->phase) {
        ExplosionFlash_DrawGlowAndRays(self, rays);
        --self->phase;
        return;
    }
    RemoveUnit(self);
}

/* 0x800EED08 */
void ExplosionFlash_DrawFadingSprites(Unit *self, uint8_t *data)
{
    if (self->phase) {
        DrawThreeFadingSprites(self, data);
        --self->phase;
        return;
    }
    RemoveUnit(self);
}

/* 0x800EED5C */
void ExplosionFlash_DrawGlowAndRays(Unit *self, uint8_t *rays)
{
    ModelPartMatrixCopy matrix;
    short screenPoint[2];
    SVECTOR points[3];
    VECTOR viewPosition;
    int gteFlag;
    uint32_t phase;
    uint32_t r;
    uint32_t b;
    uint32_t level;
    uint32_t g;
    uint32_t color;
    uint32_t half;
    uint32_t *sprite;
    uint32_t *firstPacket;
    uint32_t *packet;
    int i;
    int j;
    uint32_t ray;
    int angle;
    int leftAngle;
    int rightAngle;
    uint32_t length;
    uint32_t quarterLength;
    uint32_t middleLength;
    uint32_t tipLength;
    int shift;
    int depth;

    points[0] = *(SVECTOR *)&self->position;
    points[0].x <<= g_mapScaleShift;
    points[0].y <<= g_mapScaleShift;
    points[0].z <<= g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(points);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4) || viewPosition.z < 48)
        return;
    gte_rtps_b();
    gte_stflg(&gteFlag);
    if (gteFlag < 0)
        return;
    gte_stsxy(screenPoint);
    if (!IN_WIDE_RANGE(screenPoint[0], 352, 1024) || (uint16_t)(screenPoint[1] + 136) > 1024) /* widescreen */
        return;
    phase = self->phase;
    color = phase << 6;
    level = color * 0xff >> 8;
    r = level;
    if (r > 0xff)
        r = 0xff;
    g = level;
    if (g > 0xff)
        g = 0xff;
    b = color * 0x7f >> 8;
    if (b > 0xff)
        b = 0xff;
    /* The original has a loop here that runs once. */
    for (;;) {
        color = r | g << 8 | b << 16;
        break;
    }
    half = r >> 1;
    sprite = g_nextEffectPacket;
    firstPacket = g_nextPacket;
    length = (int)((uint16_t)self->spawn.values.spawnValue * (8 - phase)) >> 5;
    sprite[1] = color | 0xf0000000;
    sprite[3] = half | 0x22000000;
    sprite[7] = half | 0xf0000000;
    sprite[9] = 0x22000000;
    sprite[2] = sprite[8] = *(uint32_t *)&self->position.x;
    sprite[4] = sprite[10] = (uint16_t)self->position.z | 0x20000;
    sprite[0] = sprite[6] = 0x4000;
    sprite[5] = length << 16;
    sprite[11] = (length + length) << 16 | length;
    sprite += 12;
    g_nextEffectPacket = sprite;
    color = self->phase << 6;
    level = color * 0xff >> 8;
    r = level;
    if (r > 0xff)
        r = 0xff;
    g = level;
    if (g > 0xff)
        g = 0xff;
    /* The original has a loop here that runs once. */
    for (;;) {
        color = r | g << 8;
        break;
    }
    half = r;
    matrix.copy.v[0] = 4096;
    matrix.copy.v[1] = 0;
    matrix.copy.v[2] = 4096;
    matrix.copy.v[3] = 0;
    matrix.copy.v[4] = 4096;
    matrix.copy.v[5] = 0;
    matrix.copy.v[6] = 0;
    matrix.copy.v[7] = 0;
    gte_SetRotMatrix(&matrix.matrix);
    gte_SetTransMatrix(&matrix.matrix);
    packet = firstPacket;
    packet[1] = GPU_DRAW_MODE(0x20, 1, 0);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    for (i = 0; i < EXPLOSION_FLASH_RAY_COUNT; i++) {
        ray = rays[i];
        angle = (ray & 0x3f) << 6;
        leftAngle = (angle - 24) & ANGLE_MASK;
        rightAngle = (angle + 24) & ANGLE_MASK;
        length = (int)((uint16_t)self->spawn.values.spawnValue * ((ray >> 6) + 1) * (8 - self->phase)) >> 6;
        quarterLength = length >> 2;
        middleLength = length - ((length - quarterLength) >> 1);
        for (j = 0; j < 2; j++) {
            tipLength = quarterLength;
            if (j != 0)
                tipLength = length;
            shift = 12 - g_mapScaleShift;
            points[0].x = viewPosition.x + (middleLength * g_sinCosPairs[leftAngle & ANGLE_MASK][1] >> shift);
            points[0].y = viewPosition.y + (middleLength * g_sinCosPairs[leftAngle & ANGLE_MASK][0] >> shift);
            points[1].x = viewPosition.x + (tipLength * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift);
            points[1].y = viewPosition.y + (tipLength * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift);
            points[2].x = viewPosition.x + (middleLength * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift);
            points[2].y = viewPosition.y + (middleLength * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift);
            points[0].z = points[1].z = points[2].z = viewPosition.z;
            gte_ldv3c(points);
            packet[1] = half | 0x3a000000;
            gte_rtpt_b();
            packet[3] = 0;
            packet[5] = color;
            packet[7] = half;
            gte_stsxy3_g3(packet);
            points[0].x = viewPosition.x + (middleLength * g_sinCosPairs[rightAngle & ANGLE_MASK][1] >> shift);
            points[0].y = viewPosition.y + (middleLength * g_sinCosPairs[rightAngle & ANGLE_MASK][0] >> shift);
            gte_ldv0(points);
            gte_rtps();
            packet[0] = PACKET_TAG(packet + 9, 8);
            gte_stsxy(packet + 8);
            packet += 9;
        }
    }
    g_nextPacket = packet;
    depth = (viewPosition.z - ((length > quarterLength ? length : quarterLength) >> 1)) >> 2;
    if (depth <= 0)
        depth = 1;
    sprite = &g_orderingTable[depth];
    packet[-9] = *sprite | 0x8000000;
    *sprite = PACKET_ADDRESS(firstPacket);
}
