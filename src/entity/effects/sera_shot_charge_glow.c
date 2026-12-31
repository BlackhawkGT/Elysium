#include "angles.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_model_parts.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sera_particle_work.h"
#include "sera_shot_charge_states.h"
#include "struct_copies.h"

/* 0x800ED7AC */
void SeraShotChargeGlow_InitGlowParticles(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 32;
    data->particleSetting = 1;
    if (self->variant == 0) {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 64;
            data->lengths[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        }
        DrawPartsMidpointGlow(self, data);
    } else {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
            data->lengths[i] = (NEXT_RANDOM2() & 0x7f) - 64;
        }
        DrawPartsMidpointGlowPolys(self, data);
    }
    self->state++;
}

/* 0x800ED970 */
void SeraShotChargeGlow_UpdateGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector midpoint;
    if (!data->owner->subPhase) {
        RemoveModel(self);
        return;
    }
    --data->timeLeft;
    if (data->timeLeft) {
        if (!self->variant)
            DrawPartsMidpointGlow(self, data);
        else
            DrawPartsMidpointGlowPolys(self, data);
        return;
    }
    if (!self->variant) {
        midpoint = GetExtendedPartsMidpoint(self, data);
        self->position.components.x.value = (uint32_t)midpoint.x << 16;
        self->position.components.y.value = (uint32_t)midpoint.y << 16;
        self->position.components.z.value = (uint32_t)midpoint.z << 16;
        data->timeLeft = 4;
        DrawSeraShotChargeGlow(self, data);
        ++self->state;
        return;
    }
    RemoveModel(self);
}

/* 0x800EDA74 */
void SeraShotChargeGlow_FadeOut(Model *self, SeraParticleWork *data)
{
    --data->timeLeft;
    if (data->timeLeft && data->owner->subPhase) {
        DrawSeraShotChargeGlow(self, data);
        return;
    }
    RemoveModel(self);
}

#define GLOW_PACKET_FIELD(packet, field) ((packet)[offsetof(EffectPacket, field) / sizeof(*(packet))])

/* 0x800EE018 */
void DrawSeraShotChargeGlow(Model *self, SeraParticleWork *data)
{
    uint32_t *packet;
    uint32_t green;
    uint32_t yellow;
    uint32_t brightness;
    PackedPoint position;
    position.coordinates.x = self->position.components.x.parts.units;
    position.coordinates.y = self->position.components.y.parts.units;
    position.coordinates.z = self->position.components.z.parts.units;
    brightness = data->timeLeft * 32 - 1;
    packet = g_nextEffectPacket;
    GLOW_PACKET_FIELD(packet, xy) = position.packed.xy;
    GLOW_PACKET_FIELD(packet, mode) = 0x22000000;
    green = (brightness << 8) | 0xf0000000;
    yellow = brightness | green;
    GLOW_PACKET_FIELD(packet, c) = yellow | (brightness << 16);
    GLOW_PACKET_FIELD(packet, z) = position.packed.z | 0x20000;
    GLOW_PACKET_FIELD(packet, tex) = 0xe00000;
    GLOW_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    GLOW_PACKET_FIELD(packet, xy) = position.packed.xy;
    GLOW_PACKET_FIELD(packet, c) = yellow;
    GLOW_PACKET_FIELD(packet, mode) = 0x22000000;
    GLOW_PACKET_FIELD(packet, z) = position.packed.z | 0x20000;
    GLOW_PACKET_FIELD(packet, tex) = 0x1400000;
    GLOW_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    g_nextEffectPacket = packet;
}

/* 0x800EDAD8 */
void DrawPartsMidpointGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ScreenPoint screen;
    uint32_t brightness;
    ScreenPoint spark;
    short depth;
    int size;
    int i;
    uint32_t color;
    int length;
    uint32_t *packet;
    center = GetExtendedPartsMidpoint(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    size = ProjectRenderVector(&center.x, 256, &depth);
    if (size == 0) {
        return;
    }
    depth -= 8;
    if (depth <= 0) {
        depth = 1;
    }
    brightness = 256 - data->timeLeft * 8;
    packet = g_nextEffectPacket;
    for (i = 0; i < 32; i++) {
        length = (size * data->radii[i] * (data->timeLeft + 4)) >> 13;
        color = brightness >> 1;
        spark.x = ((length * (rcossin_tbl + 1)[(data->angles[i] & ANGLE_MASK) * 2]) >> 12) + screen.x;
        spark.y = ((length * rcossin_tbl[(data->angles[i] & ANGLE_MASK) * 2]) >> 12) + screen.y;
        length = (size * data->lengths[i]) >> 10;
        GLOW_PACKET_FIELD(packet, c) = color | 0xf4000000 | color << 8 | color << 16;
        GLOW_PACKET_FIELD(packet, mode) = 0x22000000;
        GLOW_PACKET_FIELD(packet, xy) = *(uint32_t *)&spark;
        HookScreenPointMadeFrom(&GLOW_PACKET_FIELD(packet, xy), &screen); /* frame interpolation */
        GLOW_PACKET_FIELD(packet, tex) = (uint32_t)length << 16;
        GLOW_PACKET_FIELD(packet, z) = (uint16_t)depth | 0x30000;
        GLOW_PACKET_FIELD(packet, tag) = 0x4000;
        packet += sizeof(EffectPacket) / sizeof(*packet);
        color = brightness >> 2;
        length = (size * data->lengths[i]) >> 8;
        GLOW_PACKET_FIELD(packet, c) = color | 0xf4000000 | color << 8 | color << 16;
        GLOW_PACKET_FIELD(packet, mode) = 0x22000000;
        GLOW_PACKET_FIELD(packet, xy) = *(uint32_t *)&spark;
        HookScreenPointMadeFrom(&GLOW_PACKET_FIELD(packet, xy), &screen); /* frame interpolation */
        GLOW_PACKET_FIELD(packet, z) = (uint16_t)depth | 0x30000;
        GLOW_PACKET_FIELD(packet, tex) = (uint32_t)length << 16;
        GLOW_PACKET_FIELD(packet, tag) = 0x4000;
        packet += sizeof(EffectPacket) / sizeof(*packet);
    }
    length = (size * 3) >> 2;
    GLOW_PACKET_FIELD(packet, c) = brightness | 0xf4000000 | brightness << 8;
    GLOW_PACKET_FIELD(packet, mode) = 0x22000000;
    GLOW_PACKET_FIELD(packet, tex) = (uint32_t)length << 16;
    CopyScreenPoint(&GLOW_PACKET_FIELD(packet, xy), &screen); /* frame interpolation */
    GLOW_PACKET_FIELD(packet, z) = (uint16_t)depth | 0x20000;
    GLOW_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    GLOW_PACKET_FIELD(packet, c) = brightness | 0xf4000000 | brightness << 8 | brightness << 16;
    length = size >> 1;
    GLOW_PACKET_FIELD(packet, mode) = 0x22000000;
    CopyScreenPoint(&GLOW_PACKET_FIELD(packet, xy), &screen); /* frame interpolation */
    GLOW_PACKET_FIELD(packet, z) = (uint16_t)depth | 0x20000;
    GLOW_PACKET_FIELD(packet, tex) = (uint32_t)length << 16;
    GLOW_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    g_nextEffectPacket = packet;
}

/* 0x800EDD94 */
void DrawPartsMidpointGlowPolys(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    uint16_t depth;
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *depthList;
    int i;
    uint32_t color;
    uint32_t shade;
    uint32_t angle;
    uint32_t leftAngle;
    uint32_t rightAngle;
    int spread;
    int scale;
    int halfWidth;
    int length;
    center = GetExtendedPartsMidpoint(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) >= 0) {
        scale = ProjectRenderVector(&center.x, 256, (short *)&depth);
        if (scale != 0) {
            depth -= 8;
            if ((int16_t)depth <= 0) {
                depth = 1;
            }
            firstPacket = g_nextPacket;
            packet = firstPacket;
            shade = (256 - (data->timeLeft << 3)) >> 2;
            GPU_PACKET_FIELD(firstPacket, DR_TPAGE, code[0]) = 0xe1000220;
            GPU_PACKET_FIELD(firstPacket, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            color = shade | 0x3a000000 | (shade << 8) | (shade << 16);
            i = 0;
            do {
                data->angles[i] += data->lengths[i] << 1;
                angle = data->angles[i] & ANGLE_MASK;
                spread = data->radii[i];
                halfWidth = (160 - spread) * 3 >> 2;
                leftAngle = (angle - halfWidth) & ANGLE_MASK;
                rightAngle = (angle + halfWidth) & ANGLE_MASK;
                length = scale * spread * (40 - data->timeLeft) >> 12;
                GPU_PACKET_FIELD(packet, POLY_G4, r1) = color;
                GPU_PACKET_FIELD(packet, POLY_G4, r0) = color;
                GPU_PACKET_FIELD(packet, POLY_G4, x1) = *(uint32_t *)&screen;
                GPU_PACKET_FIELD(packet, POLY_G4, x0) = *(uint32_t *)&screen;
                GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0;
                GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0;
                point.x = (length * *(rcossin_tbl + leftAngle * 2 + 1) >> 12) + screen.x;
                point.y = (length * rcossin_tbl[leftAngle * 2] >> 12) + screen.y;
                GPU_PACKET_FIELD(packet, POLY_G4, x2) = *(uint32_t *)&point;
                point.x = (length * *(rcossin_tbl + rightAngle * 2 + 1) >> 12) + screen.x;
                point.y = (length * rcossin_tbl[rightAngle * 2] >> 12) + screen.y;
                GPU_PACKET_FIELD(packet, POLY_G4, x3) = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
                GPU_PACKET_FIELD(packet, POLY_G4, tag) =
                    PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), GPU_PACKET_WORDS(POLY_G4) - 1);
                i++;
                packet += GPU_PACKET_WORDS(POLY_G4);
            } while (i < 32);
            g_nextPacket = packet;
            depthList = g_orderingTable + (int16_t)depth;
            GPU_PACKET_FIELD(packet - GPU_PACKET_WORDS(POLY_G4), POLY_G4, tag) = *depthList | 0x8000000;
            *depthList = PACKET_ADDRESS(firstPacket);
        }
    }
}

extern SeraParticleFunc g_seraShotChargeGlowStates[];

/* 0x800ED770 */
void UpdateSeraShotChargeGlow(Model *self)
{
    g_seraShotChargeGlowStates[self->state](self, (SeraParticleWork *)&self->rotation);
}

/* 0x800EE0D8 */
PaddedShortVector GetExtendedPartsMidpoint(void *model, SeraParticleWork *data)
{
    PaddedShortVector midpoint;
    PartPosition *inner;
    PartPosition *outer;
    ShortVector secondTip;
    inner = GetModelPartPosition(data->owner, 3);
    outer = GetModelPartPosition(data->owner, 4);
    midpoint.x = outer->x - (inner->x - outer->x);
    midpoint.y = outer->y - (inner->y - outer->y);
    midpoint.z = outer->z - (inner->z - outer->z);
    inner = GetModelPartPosition(data->owner, 6);
    outer = GetModelPartPosition(data->owner, 7);
    secondTip.x = outer->x - (inner->x - outer->x);
    secondTip.y = outer->y - (inner->y - outer->y);
    secondTip.z = outer->z - (inner->z - outer->z);
    midpoint.x = (midpoint.x + secondTip.x) >> 1;
    midpoint.y = (midpoint.y + secondTip.y) >> 1;
    midpoint.z = (midpoint.z + secondTip.z) >> 1;
    return midpoint;
}
