#include "angles.h"
#include "electric_ball.h"
#include "electric_ball_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "scene_entity_functions.h"
#include "sera_particle_work.h"
#include "struct_copies.h"
#include "entity.h"
#include "flicker_sprite.h"
#include "player_struct.h"
#include "random.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800EC750 */
void DrawElectricBallGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    uint16_t depth;
    int scale;
    uint32_t *packet;
    uint32_t brightness;
    uint32_t shade;
    int size;
    int i;

    center = GetElectricBallPartsMidpoint(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    scale = ProjectRenderVector(&center.x, 640, (short *)&depth);
    if (scale == 0) {
        return;
    }
    depth -= 8;
    if ((short)depth <= 0) {
        depth = 1;
    }
    brightness = 256 - (data->timeLeft << 3);
    packet = g_nextEffectPacket;
    for (i = 0; i < 32; i++) {
        size = scale * data->radii[i] * (data->timeLeft + 7) >> 13;
        point.x = (size * *(rcossin_tbl + (data->angles[i] & ANGLE_MASK) * 2 + 1) >> 12) + screen.x;
        point.y = (size * rcossin_tbl[(data->angles[i] & ANGLE_MASK) * 2] >> 12) + screen.y;
        size = scale * data->lengths[i] >> 10;
        shade = brightness >> 2;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000 | (shade << 8) | (shade << 16);
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)size << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
        size = scale * data->lengths[i] >> 8;
        shade = brightness >> 3;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000;
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)size << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
        if (data->timeLeft < 16) {
            shade = 256 - (data->timeLeft << 4);
            size = scale * data->lengths[i] >> 10;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000 | (shade << 8) | (shade << 16);
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
            HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)size << 16;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            packet += GPU_PACKET_WORDS(EffectPacket);
        }
    }
    size = scale;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)size << 16;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    packet += GPU_PACKET_WORDS(EffectPacket);
    size >>= 1;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8) | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)size << 16;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    packet += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = packet;
}

/* 0x800F3224 */
void ElectricBall_Discharge(Model *self)
{
    uint32_t color;
    PackedPoint center;
    EntityPosition target;
    uint32_t *packet;
    Model *childModel;
    SceneObject *childObject;
    EntityPosition *position;
    int remaining;
    int heading;
    ElectricBallSparkWork *data = ELECTRIC_BALL_SPARK_WORK(self);
    switch (self->phase) {
        case 0:
            self->spawn.settings.spawnSetting = 16;
            self->spawn.settings.spawnSetting2 = 0;
            switch (self->variant) {
                case 0:
                    self->phase = 1;
                    break;
                case 4:
                    self->phase = 3;
                    break;
            }
            break;
        case 1:
            if ((signed char)--self->spawn.settings.spawnSetting < 8) {
                PlaySoundAt(SOUND_ELECTRIC_BALL_SHOT, &self->position.coordinates);
                heading = (NEXT_RANDOM2() & 0xf) << 8;
                remaining = 4;
                do {
                    childObject = CreateStageObject();
                    if (childObject != 0) {
                        childObject->flags = 1;
                        childObject->spawnFlags |= 2;
                        childObject->type = 0x23;
                        childObject->variant = 1;
                        childObject->position.coordinates = self->position.coordinates;
                        childObject->velocity.x = 0;
                        childObject->velocity.y = 0;
                        childObject->velocity.z = -((NEXT_RANDOM2() & 0x1f) + 64) * 4;
                        childObject->acceleration.y = 32;
                        childObject->rotation.pitch = 0;
                        childObject->rotation.heading = heading;
                        childObject->rotation.roll = 0;
                        childObject->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x7f) + 128;
                        childObject->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting3;
                    }
                    heading += ANGLE_90;
                } while (--remaining != 0);
                self->velocity.y = 0;
                self->phase = 2;
            }
            self->position.components.x.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].acceleration.x;
            self->position.components.y.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].acceleration.y;
            self->position.components.z.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].acceleration.z;
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y += 32, 0);
            if ((self->velocity.y < 0 ? -self->velocity.y : self->velocity.y) <= 32) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            if ((signed char)--self->spawn.settings.spawnSetting < 8) {
                data->remainingShots = 6;
                self->phase = 4;
            }
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                position = &self->position.coordinates;
                PlaySoundAt(SOUND_ELECTRIC_BALL_SHOT, position);
                childObject = CreateStageObject();
                if (childObject != 0) {
                    childObject->flags = 1;
                    childObject->spawnFlags |= 2;
                    childObject->type = 0;
                    childObject->position.coordinates = *position;
                    *(uint32_t *)&childObject->velocity = 0;
                    childObject->velocity.z = -1280;
                    target = g_player.position.coordinates;
                    target.y.parts.units -= 128;
                    childObject->rotation.pitch = GetPitchTo(position, &target) + ANGLE_180;
                    childObject->rotation.heading = GetHeadingTo(position, &target) + ANGLE_180;
                    childObject->rotation.roll = 0;
                    childObject->spawn.values.spawnValue = 150;
                    childObject->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting3;
                }
                childModel = CreateStageModel();
                if (childModel != 0) {
                    childModel->flags = 1;
                    childModel->type = 0x5a;
                    childModel->subtype = 0;
                    childModel->spawnFlags |= 6;
                    childModel->variant = 2;
                    childModel->position.coordinates = *position;
                }
                self->spawn.settings.spawnSetting2 = 0x10;
                if (--data->remainingShots == 0) {
                    self->phase = 5;
                }
            } else {
                self->spawn.settings.spawnSetting2--;
            }
            break;
        case 5:
            if (--*(signed char *)&self->spawn.settings.spawnSetting == 0) {
                RemoveModel(self);
                return;
            }
            break;
    }
    packet = g_nextEffectPacket;
    center.coordinates.x = self->position.components.x.parts.units;
    center.coordinates.y = self->position.components.y.parts.units;
    center.coordinates.z = self->position.components.z.parts.units;
    GetElectricBallBlinkColor(&color, (signed char)self->spawn.settings.spawnSetting, self->variant);
    EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
    EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
    EFFECT_PACKET_FIELD(packet, xy) = center.packed.xy;
    EFFECT_PACKET_FIELD(packet, z) = center.packed.z | 0x20000;
    EFFECT_PACKET_FIELD(packet, tex) = 0x600000;
    EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
    EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
    EFFECT_PACKET_FIELD(packet, xy) = center.packed.xy;
    EFFECT_PACKET_FIELD(packet, z) = center.packed.z | 0x20000;
    EFFECT_PACKET_FIELD(packet, tex) = 0x400000;
    EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    g_nextEffectPacket = packet;
}
