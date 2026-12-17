#include "effect_functions.h"
#include "angles.h"
#include "entity.h"
#include "random.h"
#include "sera_beam_charge.h"
#include "sera_particle_work.h"
#include "game_functions.h"
#include "electric_ball.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "struct_copies.h"
#include "sound_names.h"

/* 0x800EF0A0 */
void SeraBeamFloorSparks_Init(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    uint32_t random;
    data->owner = self->spawn.owner;
    data->timeLeft = 4;
    data->particleSetting = 0;
    for (i = 0; i < 32; i++) {
        random = NEXT_RANDOM2();
        data->angles[i] = ((i << 7) + (random & 0x7f)) & ANGLE_MASK;
        random = NEXT_RANDOM2();
        data->radii[i] = (random & 0x7f) + 64;
        random = NEXT_RANDOM2();
        data->lengths[i] = (random & 0x3f) + 16;
    }
    DrawSeraBeamFloorSparks(self, data);
    self->state++;
}

/* 0x800EDB80 */
void SeraBeamCharge_Init(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 47;
    data->particleSetting = 0;
    if (self->variant == 0) {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & ANGLE_MASK;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 64;
            data->lengths[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        }
        SeraBeamCharge_DrawSparkRing(self, data);
        PlaySoundAt(SOUND_SERA_BEAM_CHARGE, &self->position.coordinates);
    } else {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & ANGLE_MASK;
            data->radii[i] = (NEXT_RANDOM2() & 0xf) + 16;
            data->lengths[i] = (NEXT_RANDOM2() & 0x7f) + 64;
        }
        SeraBeamCharge_DrawRadiatingRays(self, data);
    }
    self->state++;
}

/* 0x800EEDBC */
void SeraBeamCharge_DrawFlickeringGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector point;
    ElectricBallScreenPoint screen;
    uint16_t depth;
    uint32_t *packet;
    int scale;
    uint32_t size;
    point = SeraBeamCharge_GetPart7Point(self, data);
    if (TransformPlayerRenderVector(&point.x, &screen.x) >= 0) {
        scale = ProjectRenderVector(&point.x, (data->timeLeft << 4) + 128, (short *)&depth);
        if (scale != 0) {
            packet = g_nextEffectPacket;
            size = scale * 3 >> 1;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4ffffff;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
            packet += GPU_PACKET_WORDS(EffectPacket);
            size = scale * ((NEXT_RANDOM2() & 0x1f) + 320) >> 8;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf400ffff;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
            packet += GPU_PACKET_WORDS(EffectPacket);
            size = scale * ((NEXT_RANDOM2() & 0x1f) + 512) >> 8;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4ffff00;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
            packet += GPU_PACKET_WORDS(EffectPacket);
            size = scale * ((NEXT_RANDOM2() & 7) + 768) >> 8;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4101000;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x10000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (size - 2) << 16 | size;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            packet += GPU_PACKET_WORDS(EffectPacket);
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4101000;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x10000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (size + 2) << 16 | size;
            packet += GPU_PACKET_WORDS(EffectPacket);
            g_nextEffectPacket = packet;
        }
    }
}

/* 0x800EF1E8 */
void DrawSeraBeamFloorSparks(Model *self, SeraParticleWork *data)
{
    PaddedShortVector point;
    ElectricBallScreenPoint screen;
    uint16_t depth;
    uint32_t *packet;
    int scale;
    uint32_t size;
    uint16_t brightness;

    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(&point.x, &screen) < 0) {
        return;
    }
    scale = ProjectRenderVector(&point.x, 80, (short *)&depth);
    if (scale == 0) {
        return;
    }
    brightness = (data->timeLeft << 6) - 1;
    packet = g_nextEffectPacket;
    size = scale * 3 >> 1;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8) | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
    packet += GPU_PACKET_WORDS(EffectPacket);
    size = scale * ((NEXT_RANDOM2() & 0x1f) + 320) >> 8;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
    packet += GPU_PACKET_WORDS(EffectPacket);
    size = scale * ((NEXT_RANDOM2() & 0x1f) + 512) >> 8;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = (brightness << 8) | 0xf4000000 | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
    packet += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = packet;
}

/* 0x800EF19C */
void SeraBeamFloorSparks_DrawUntilDone(Model *self, SeraParticleWork *data)
{
    --data->timeLeft;
    if (data->timeLeft) {
        DrawSeraBeamFloorSparks(self, data);
        return;
    }
    RemoveModel(self);
}
