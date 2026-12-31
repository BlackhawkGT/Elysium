#include "angles.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_missile_glow_callbacks.h"
#include "sera_missile_glow_work.h"
#include "sera_ray_drawing.h"

/* 0x800ED290 */
void SeraMissileGlow_InitGlowParticles(Model *self, SeraMissileGlowWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 31;
    data->particleSetting = 1;
    if (self->variant < 2) {
        for (i = 0; i < 24; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->lifetimes[i] = (NEXT_RANDOM2() & 0xf) + 16;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
            data->sizes[i] = (NEXT_RANDOM2() & 0x3f) + 32;
        }
        SeraMissileGlow_DrawParticles(self, data);
        self->state++;
        return;
    }
    for (i = 0; i < 24; i++) {
        data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
        data->lifetimes[i] = (NEXT_RANDOM2() & 0xf) + 16;
        data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
        data->sizes[i] = (NEXT_RANDOM2() & 0x7f) - 64;
    }
    SeraMissileGlow_DrawRays(self, data);
    self->state++;
}

/* 0x800ED4A4 */
void SeraMissileGlow_UpdateGlow(Model *self, SeraMissileGlowWork *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    if ((signed char)data->owner->flags != 0) {
        if (self->variant < 2) {
            SeraMissileGlow_DrawParticles(self, data);
        } else {
            SeraMissileGlow_DrawRays(self, data);
        }
    } else {
        RemoveModel(self);
    }
}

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

extern SeraMissileGlowFunc g_seraMissileGlowStates[];

/* 0x800ED254 */
void UpdateSeraMissileGlow(Model *self)
{
    g_seraMissileGlowStates[self->state](self, (SeraMissileGlowWork *)&self->rotation);
}
