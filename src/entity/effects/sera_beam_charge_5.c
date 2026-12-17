#include "angles.h"
#include "attached_flame_work.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_views.h"
#include "effect_functions.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "sera_beam_charge.h"
#include "sera_light_trail_work.h"
#include "sera_particle_work.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "electric_ball.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "model_part_transform_views.h"

/* 0x800EDF50 */
void SeraBeamCharge_GrowGlow(Model *self, SeraParticleWork *data)
{
    if (data->owner->subPhase) {
        data->timeLeft--;
        if (data->timeLeft != 0) {
            SeraBeamCharge_DrawLayeredGlow(self, data);
        } else {
            data->timeLeft = 8;
            SeraBeamCharge_DrawFlickeringGlow(self, data);
            self->state++;
        }
    } else {
        RemoveModel(self);
    }
}

/* 0x800EE82C */
void SeraLightTrail_Init(Model *self, SeraLightTrailWork *trail)
{
    uint32_t random;
    uint8_t headingSetting;
    uint8_t *owner;
    short partPosition[3];
    short localPoint[3];
    owner = (uint8_t *)&g_actors[(signed char)self->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
    trail->head = 0;
    trail->count = 0;
    random = NEXT_RANDOM2();
    trail->riseSpeed = (random & 0xf) + 32;
    headingSetting = self->spawn.settings.spawnSetting4;
    random = g_randomSeed = NEXT_RANDOM_SEED2(random);
    trail->heading = ((int)((uint32_t)headingSetting << 24) >> 18) + (random & 0x3f) - 32;
    self->spawn.values.spawnValue2 = (signed char)self->spawn.settings.spawnSetting3 << 4;
    localPoint[0] = 0;
    localPoint[1] = 0;
    localPoint[2] = 0;
    TransformPointByModelPart(owner, (signed char)self->spawn.settings.spawnSetting2, localPoint, partPosition);
    trail->x[0] = partPosition[0];
    trail->y[0] = partPosition[1];
    trail->z[0] = partPosition[2];
    trail->colorStep = 0x60606;
    trail->width = 1;
    self->state++;
    trail->drawMode = 0xe1000260;
    DrawSeraLightTrail(self, trail);
    trail->drawMode = 0xe1000220;
    DrawSeraLightTrail(self, trail);
}

/* 0x800EE074 */
void SeraBeamCharge_DrawSparkRing(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    uint16_t depth;
    int scale;
    uint32_t *packet;
    uint32_t brightness;
    uint32_t shade;
    int sparkSize;
    int i;

    center = SeraBeamCharge_GetPart7Point(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    scale = ProjectRenderVector(&center.x, 640, (short *)&depth);
    if (scale == 0) {
        return;
    }
    depth -= 32;
    if ((short)depth <= 0) {
        depth = 1;
    }
    brightness = 192 - (data->timeLeft << 2);
    packet = g_nextEffectPacket;
    for (i = 0; i < 32; i++) {
        sparkSize = (scale * data->radii[i] * (data->timeLeft + 8) * 3) >> 15;
        point.x = (sparkSize * *(rcossin_tbl + (data->angles[i] & ANGLE_MASK) * 2 + 1) >> 12) + screen.x;
        point.y = (sparkSize * rcossin_tbl[(data->angles[i] & ANGLE_MASK) * 2] >> 12) + screen.y;
        sparkSize = scale * data->lengths[i] >> 7;
        shade = brightness >> 3;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000 | (shade << 8);
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
        if (data->timeLeft < 32) {
            shade = 128 - data->timeLeft * 4;
            sparkSize = scale * data->lengths[i] >> 9;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000 | (shade << 8) | (shade << 16);
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
            HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x40000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            packet += GPU_PACKET_WORDS(EffectPacket);
        }
    }
    sparkSize = scale;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = (brightness << 8) | 0xf4000000 | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    packet += GPU_PACKET_WORDS(EffectPacket);
    sparkSize = sparkSize * 3 >> 2;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8) | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    packet += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = packet;
}
