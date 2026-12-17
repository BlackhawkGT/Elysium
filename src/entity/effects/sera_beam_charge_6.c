#include "angles.h"
#include "electric_ball.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "game_macros.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_missile_glow_callbacks.h"
#include "sera_missile_glow_work.h"
#include "struct_copies.h"
#include "sera_particle_work.h"
#include "sera_ray_drawing.h"

/* 0x800ED820 */
void SeraMissileGlow_DrawRays(Model *self, SeraMissileGlowWork *data)
{
    ResidualVector center;
    uint16_t depth;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *orderingTable;
    int i;
    uint32_t brightness;
    uint32_t angle;
    uint32_t leftAngle;
    uint32_t rightAngle;
    int size;
    int halfWidth;
    int radius;
    center = GetOwnerPosition(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) >= 0) {
        size = ProjectRenderVector(&center.x, 1024, (short *)&depth);
        if (size != 0) {
            depth -= 8;
            if ((int16_t)depth <= 0) {
                depth = 1;
            }
            firstPacket = g_nextPacket;
            packet = firstPacket;
            GPU_PACKET_FIELD(firstPacket, DR_TPAGE, code[0]) = 0xe1000240;
            GPU_PACKET_FIELD(firstPacket, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            i = 0;
            do {
                if (--data->lifetimes[i] == 0) {
                    data->lifetimes[i] = (NEXT_RANDOM2() & 0xf) + 16;
                }
                brightness = (256 - (data->lifetimes[i] << 3)) >> 1;
                data->angles[i] += data->sizes[i] << 1;
                angle = data->angles[i] & ANGLE_MASK;
                halfWidth = (160 - data->radii[i]) * 3 >> 1;
                leftAngle = (angle - halfWidth) & ANGLE_MASK;
                rightAngle = (angle + halfWidth) & ANGLE_MASK;
                radius = size * data->radii[i] * data->lifetimes[i] >> 13;
                GPU_PACKET_FIELD(packet, POLY_G3, r0) =
                    brightness | 0x32000000 | (brightness << 8) | (brightness << 16);
                GPU_PACKET_FIELD(packet, POLY_G3, r2) = 0;
                GPU_PACKET_FIELD(packet, POLY_G3, r1) = 0;
                GPU_PACKET_FIELD(packet, POLY_G3, x0) = *(uint32_t *)&screen;
                point.x = (radius * *(rcossin_tbl + leftAngle * 2 + 1) >> 12) + screen.x;
                point.y = (radius * rcossin_tbl[leftAngle * 2] >> 12) + screen.y;
                GPU_PACKET_FIELD(packet, POLY_G3, x1) = *(uint32_t *)&point;
                point.x = (radius * *(rcossin_tbl + rightAngle * 2 + 1) >> 12) + screen.x;
                point.y = (radius * rcossin_tbl[rightAngle * 2] >> 12) + screen.y;
                GPU_PACKET_FIELD(packet, POLY_G3, x2) = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 7, &screen); /* frame interpolation */
                GPU_PACKET_FIELD(packet, POLY_G3, tag) =
                    PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), GPU_PACKET_WORDS(POLY_G3) - 1);
                i++;
                packet += GPU_PACKET_WORDS(POLY_G3);
            } while (i < 24);
            g_nextPacket = packet;
            orderingTable = g_orderingTable + (int16_t)depth;
            GPU_PACKET_FIELD(packet - GPU_PACKET_WORDS(POLY_G3), POLY_G3, tag) = *orderingTable | 0x6000000;
            *orderingTable = PACKET_ADDRESS(firstPacket);
        }
    }
}

/* 0x800EE92C */
void SeraBeamCharge_DrawLayeredGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    short z;
    int size;
    int radius;
    int brightness;
    uint32_t color;
    int innerRadius;
    uint32_t *effectPacket;
    uint32_t *packet;
    int i;
    int angle;
    int spread;
    short leftAngle;
    short rightAngle;
    int length;
    uint32_t *orderingTable;
    center = SeraBeamCharge_GetPart7Point(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    size = ProjectRenderVector(&center.x, 256, &z);
    if (size == 0) {
        return;
    }
    size = size * (5 - data->timeLeft) >> 1;
    brightness = data->timeLeft << 4;
    effectPacket = g_nextEffectPacket;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = 0xf4ffffff;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    radius = size * 3 >> 1;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = radius << 16;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = 0xf400ffff;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    radius = size * 320 >> 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = radius << 16;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = 0xf4ffff00;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (size * 512 >> 8) << 16;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    radius = size * 1024 >> 8;
    color = 0xf4000000 | (brightness << 8) | (brightness << 16);
    innerRadius = size * 256 >> 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = color;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x10000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (radius - innerRadius) << 16 | radius;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = color;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x10000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (radius + innerRadius) << 16 | radius;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = effectPacket;
    size = ProjectRenderVector(&center.x, ((4 - data->timeLeft) << 8) + 768, &z);
    if (size == 0) {
        return;
    }
    z -= 8;
    if ((short)z <= 0) {
        z = 1;
    }
    effectPacket = g_nextPacket;
    effectPacket[1] = 0xe1000240;
    effectPacket[0] = PACKET_TAG(effectPacket + 2, 1);
    packet = effectPacket + 2;
    for (i = 0; i < 32; i++) {
        spread = (160 - data->radii[i]) * 3 >> 2;
        angle = data->angles[i];
        leftAngle = angle - spread & ANGLE_MASK;
        rightAngle = angle + spread & ANGLE_MASK;
        length = size * data->radii[i] * (8 - data->timeLeft);
        radius = length >> 8;
        innerRadius = length >> 11;
        packet[1] = packet[3] = 0x3a000000;
        packet[5] = packet[7] = (brightness << 8) | (brightness << 16);
        point.x = (radius * SERA_COS(leftAngle) >> 12) + screen.x;
        point.y = (radius * SERA_SIN(leftAngle) >> 12) + screen.y;
        packet[2] = *(uint32_t *)&point;
        point.x = (radius * SERA_COS(rightAngle) >> 12) + screen.x;
        point.y = (radius * SERA_SIN(rightAngle) >> 12) + screen.y;
        packet[4] = *(uint32_t *)&point;
        point.x = (innerRadius * SERA_COS(leftAngle) >> 12) + screen.x;
        point.y = (innerRadius * SERA_SIN(leftAngle) >> 12) + screen.y;
        packet[6] = *(uint32_t *)&point;
        point.x = (innerRadius * SERA_COS(rightAngle) >> 12) + screen.x;
        point.y = (innerRadius * SERA_SIN(rightAngle) >> 12) + screen.y;
        packet[8] = *(uint32_t *)&point;
        packet[0] = PACKET_TAG(packet + 9, 8);
        HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
        packet += 9;
    }
    g_nextPacket = packet;
    orderingTable = &g_orderingTable[(short)z];
    packet[-9] = *orderingTable | 0x8000000;
    *orderingTable = PACKET_ADDRESS(effectPacket);
}

/* 0x800ED510 */
void SeraMissileGlow_DrawParticles(Model *self, SeraMissileGlowWork *data)
{
    ResidualVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    uint16_t depth;
    int scale;
    uint32_t *packet;
    uint32_t brightness;
    int size;
    int life;
    int i;

    center = GetOwnerPosition(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    scale = ProjectRenderVector(&center.x, 1024, (short *)&depth);
    if (scale == 0) {
        return;
    }
    depth -= 8;
    if ((short)depth <= 0) {
        depth = 1;
    }
    packet = g_nextEffectPacket;
    for (i = 0; i < 24; i++) {
        if (--data->lifetimes[i] == 0) {
            data->lifetimes[i] = (NEXT_RANDOM2() & 0xf) + 16;
        }
        life = data->lifetimes[i];
        size = scale * data->radii[i] * life >> 13;
        data->angles[i] = (data->angles[i] + (data->sizes[i] >> 2)) & ANGLE_MASK;
        point.x = (size * *(rcossin_tbl + (data->angles[i] & ANGLE_MASK) * 2 + 1) >> 12) + screen.x;
        point.y = (size * rcossin_tbl[(data->angles[i] & ANGLE_MASK) * 2] >> 12) + screen.y;
        brightness = (256 - (life << 3)) >> 1;
        size = scale * data->sizes[i] * (32 - data->lifetimes[i]) >> 17;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8);
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
        brightness >>= 1;
        size >>= 1;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8);
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
    }
    if (self->variant == 0) {
        size = scale >> 4;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4ffff00;
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42ffffff;
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x10000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
        GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4ffffff;
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x10000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 17 | size;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
    }
    g_nextEffectPacket = packet;
}
