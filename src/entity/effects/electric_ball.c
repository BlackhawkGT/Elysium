#include "game_functions.h"
#include "player_struct.h"
#include "sera_particle_work.h"
#include "struct_copies.h"
#include "electric_ball_states.h"
#include "player.h"
#include "angles.h"
#include "electric_ball.h"
#include "flicker_sprite.h"
#include "entity.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "random.h"
#include "sine_cosine_table.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "effect_functions.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "entity_dispatch.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EC344 */
void UpdateElectricBall_Variant1(Model *self)
{
    ((ParticleAction2 *)g_electricBallVariant1States)[self->state]((uint8_t *)self, (uint8_t *)&self->rotation);
}

/* 0x800EC6EC */
void ElectricBall_DrawArcs(Model *self, SeraParticleWork *data)
{
    --data->timeLeft;
    if (data->timeLeft && data->owner->subPhase)
        DrawElectricBallLines(self, data);
    else
        RemoveModel(self);
}

/* 0x800ECCEC */
void DrawElectricBallLines(Model *model, SeraParticleWork *data)
{
    RecoveredShortVector3 center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    short depth;
    uint32_t brightness;
    uint32_t shade;
    uint32_t color;
    int size;
    uint32_t *effectPacket;
    uint32_t *packet;
    uint32_t *orderingTable;
    int i;
    uint32_t angle;
    short leftAngle;
    short rightAngle;
    short spread;
    int halfWidth;
    int length;
    int innerLength;
    center.x = model->position.components.x.parts.units;
    center.y = model->position.components.y.parts.units;
    center.z = model->position.components.z.parts.units;
    brightness = data->timeLeft * 32 - 1;
    effectPacket = g_nextEffectPacket;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = brightness | 0xf0000000 | brightness << 8 | brightness << 16;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, xy) = *(uint32_t *)&center;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = 0x20000 | (uint16_t)center.z;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = 0xe00000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, xy) = *(uint32_t *)&center;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = brightness | 0xf0000000 | brightness << 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = (uint16_t)center.z | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = 0x1400000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    size = (6 - data->timeLeft) * 64;
    shade = brightness << 1;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = shade | 0xf0000000 | shade << 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, xy) = *(uint32_t *)&center;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = 0x20000 | (uint16_t)center.z;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (uint32_t)(size >> 1) << 16 | size;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = shade | 0xf0000000 | shade << 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, xy) = *(uint32_t *)&center;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = 0x20000 | (uint16_t)center.z;
    length = 3 * size;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (uint32_t)length << 16 | size;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    shade = brightness >> 1;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    size = (5 - data->timeLeft) * 128;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = shade | 0xf0000000 | shade << 8 | shade << 16;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, xy) = *(uint32_t *)&center;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = 0x20000 | (uint16_t)center.z;
    length = size * 3 >> 2;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (uint32_t)length << 16 | size;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = shade | 0xf0000000 | shade << 8 | shade << 16;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, xy) = *(uint32_t *)&center;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = 0x20000 | (uint16_t)center.z;
    length = size * 5 >> 2;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (uint32_t)length << 16 | size;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = effectPacket;
    if (TransformPlayerRenderVector(&center.x, &screen.x) >= 0) {
        size = ProjectRenderVector(&center.x, ((4 - data->timeLeft) << 8) + 768, &depth);
        if (size != 0) {
            depth -= 8;
            if (depth <= 0) {
                depth = 1;
            }
            effectPacket = g_nextPacket;
            packet = effectPacket;
            brightness = (data->timeLeft + 1) * 8;
            GPU_PACKET_FIELD(effectPacket, DR_TPAGE, code[0]) = 0xe1000240;
            GPU_PACKET_FIELD(effectPacket, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            color = brightness | (brightness << 8) | (brightness << 16);
            i = 0;
            do {
                spread = data->radii[i];
                angle = data->angles[i];
                halfWidth = (160 - spread) * 3 >> 2;
                leftAngle = (angle - halfWidth) & ANGLE_MASK;
                rightAngle = (angle + halfWidth) & ANGLE_MASK;
                length = size * spread * (40 - data->timeLeft) >> 12;
                packet[5] = packet[7] = color;
                packet[1] = packet[3] = 0x3a000000;
                point.x = (length * *(rcossin_tbl + leftAngle * 2 + 1) >> 12) + screen.x;
                innerLength = length >> 2;
                point.y = (length * rcossin_tbl[leftAngle * 2] >> 12) + screen.y;
                packet[2] = *(uint32_t *)&point;
                point.x = (length * *(rcossin_tbl + rightAngle * 2 + 1) >> 12) + screen.x;
                point.y = (length * rcossin_tbl[rightAngle * 2] >> 12) + screen.y;
                packet[4] = *(uint32_t *)&point;
                point.x = (innerLength * *(rcossin_tbl + leftAngle * 2 + 1) >> 12) + screen.x;
                point.y = (innerLength * rcossin_tbl[leftAngle * 2] >> 12) + screen.y;
                packet[6] = *(uint32_t *)&point;
                point.x = (innerLength * *(rcossin_tbl + rightAngle * 2 + 1) >> 12) + screen.x;
                point.y = (innerLength * rcossin_tbl[rightAngle * 2] >> 12) + screen.y;
                packet[8] = *(uint32_t *)&point;
                packet[0] = PACKET_TAG(packet + 9, 8);
                i++;
                HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
                packet += 9;
            } while (i < 32);
            orderingTable = g_orderingTable + depth;
            g_nextPacket = packet;
            GPU_PACKET_FIELD(packet - GPU_PACKET_WORDS(POLY_G4), POLY_G4, tag) = *orderingTable | 0x8000000;
            *orderingTable = PACKET_ADDRESS(effectPacket);
        }
    }
}

/* 0x800ED1A4 */
PaddedShortVector GetElectricBallPartsMidpoint(void *unused, SeraParticleWork *data)
{
    PartPosition *part3;
    PartPosition *part6;
    PaddedShortVector midpoint;
    part3 = GetModelPartPosition(data->owner, 3);
    part6 = GetModelPartPosition(data->owner, 6);
    midpoint.x = ((int)part3->x + part6->x) >> 1;
    midpoint.y = ((int)part3->y + part6->y) >> 1;
    midpoint.z = ((int)part3->z + part6->z) >> 1;
    return midpoint;
}

/* 0x800F2A38 */
void ElectricBall_Init(Model *self)
{
    self->flags &= ~ENTITY_VISIBLE;
    switch (self->variant) {
        case 0:
        case 1:
        case 4:
            ENTITY_START_STATE(self, 1);
            ElectricBall_Charge(self);
            return;
        case 2:
        case 3:
            ENTITY_START_STATE(self, 3);
            ElectricBall_Burst(self);
    }
}

/* 0x800F2AA8 */
void ElectricBall_Charge(Model *self)
{
    uint32_t color;
    PackedPoint center;
    uint32_t *packet;
    SceneObject *child;
    EntityPosition *position;
    int i;
    uint32_t random;
    int angle;
    int rise, reach;
    int heightOffset;
    short size;
    short distance;
    int dx;
    TimedPoint *sparks = ELECTRIC_BALL_SPARKS(self);
    switch (self->phase) {
        case 0:
            for (angle = 0; angle < 16; angle++)
                sparks[angle].t = 0;
            self->spawn.settings.spawnSetting = 16;
            self->spawn.settings.spawnSetting2 = 0;
            self->phase = 1;
            break;
        case 1:
            angle = 3;
            if ((signed char)self->spawn.settings.spawnSetting < 7)
                angle = 1;
            if (((signed char)self->spawn.settings.spawnSetting2 & angle) == 0) {
                random = NEXT_RANDOM_SEED2(g_randomSeed);
                angle = random & ANGLE_MASK;
                g_randomSeed = NEXT_RANDOM_SEED2(random);
                heightOffset = (g_randomSeed & 0xff) - 127;
                for (i = 16; i != 0;) {
                    i--;
                    if (sparks[i].t == 0) {
                        distance = (NEXT_RANDOM2() & 0x1f) + 128;
                        sparks[i].x = self->position.components.x.parts.units +
                                      (*(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) * distance >> 12);
                        sparks[i].y = self->position.components.y.parts.units - heightOffset;
                        sparks[i].z = self->position.components.z.parts.units +
                                      (rcossin_tbl[(angle & ANGLE_MASK) * 2] * distance >> 12);
                        sparks[i].t = 16;
                        break;
                    }
                }
            }
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                self->spawn.settings.spawnSetting2 = --self->spawn.settings.spawnSetting;
                if ((signed char)self->spawn.settings.spawnSetting == 0)
                    self->phase = 2;
            } else {
                self->spawn.settings.spawnSetting2--;
            }
            break;
        case 2:
            i = 16;
            do {
                i--;
            } while (sparks[i].t == 0 && i != 0);
            if (i == 0) {
                switch (self->variant) {
                    case 0:
                    case 4:
                        ENTITY_START_STATE(self, 2);
                        return;
                    case 1:
                        child = CreateStageObject();
                        if (child != 0) {
                            position = &self->position.coordinates;
                            PlaySoundAt(0x1e1, position);
                            child->flags = 1;
                            child->spawnFlags |= 2;
                            child->type = 0x2f;
                            child->variant = 0;
                            child->position.coordinates = *position;
                            child->velocity.x = 0;
                            child->velocity.y = 0;
                            child->velocity.z = -((NEXT_RANDOM2() & 0x1f) + 64) * 4;
                            child->acceleration.y = 32;
                            child->rotation.pitch = 0;
                            child->rotation.heading = self->rotation.heading;
                            child->rotation.roll = 0;
                            child->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x7f) + 128;
                            child->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting3;
                        }
                        RemoveModel(self);
                        return;
                    default:
                        return;
                }
            }
            break;
    }
    switch (self->variant) {
        case 0:
        case 4:
            self->position.components.x.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].acceleration.x;
            self->position.components.y.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].acceleration.y;
            self->position.components.z.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].acceleration.z;
            break;
        case 1:
            self->position.components.x.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].pitchSpeed;
            self->position.components.y.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].turnSpeed;
            self->position.components.z.parts.units =
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].pitchAcceleration;
            break;
    }
    packet = g_nextEffectPacket;
    center.coordinates.x = self->position.components.x.parts.units;
    center.coordinates.y = self->position.components.y.parts.units;
    center.coordinates.z = self->position.components.z.parts.units;
    self->velocity.z = (16 - (signed char)self->spawn.settings.spawnSetting) << 1;
    i = 16;
    do {
        i--;
        if (sparks[i].t != 0) {
            sparks[i].t--;
            GetElectricBallBlinkColor(&color, sparks[i].t, self->variant);
            if (sparks[i].t < 7) {
                angle = GetPitchToShort(&center.coordinates.x, &sparks[i].x);
                rise = self->velocity.z * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12;
                reach = self->velocity.z * *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) >> 12;
                angle = GetHeadingToShort(&center.coordinates.x, &sparks[i].x);
                dx = reach * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12;
                reach = reach * *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) >> 12;
                sparks[i].x += dx;
                sparks[i].y += rise;
                sparks[i].z += reach;
            }
            FIEffectPlacePair(packet, 6, 2 * i, sparks[i].t == 15); /* frame interpolation */
            EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
            EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
            EFFECT_PACKET_FIELD(packet, xy) = *(uint32_t *)&sparks[i];
            EFFECT_PACKET_FIELD(packet, z) = (uint16_t)sparks[i].z | 0x20000;
            EFFECT_PACKET_FIELD(packet, tex) = 0x200000;
            EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
            packet += sizeof(EffectPacket) / sizeof(*packet);
            EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
            EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
            EFFECT_PACKET_FIELD(packet, xy) = *(uint32_t *)&sparks[i];
            EFFECT_PACKET_FIELD(packet, z) = (uint16_t)sparks[i].z | 0x20000;
            EFFECT_PACKET_FIELD(packet, tex) = 0x100000;
            EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
            packet += sizeof(EffectPacket) / sizeof(*packet);
        }
    } while (i != 0);
    GetElectricBallBlinkColor(&color, (signed char)self->spawn.settings.spawnSetting2, self->variant);
    size = (16 - (signed char)self->spawn.settings.spawnSetting) << 3;
    EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
    EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
    FIEffectColorsJumped(packet, self->spawn.settings.spawnSetting2 == self->spawn.settings.spawnSetting); /* frame interpolation */
    EFFECT_PACKET_FIELD(packet, xy) = center.packed.xy;
    EFFECT_PACKET_FIELD(packet, z) = (uint16_t)center.packed.z | 0x20000;
    EFFECT_PACKET_FIELD(packet, tex) = size << 16;
    EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
    EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
    FIEffectColorsJumped(packet, self->spawn.settings.spawnSetting2 == self->spawn.settings.spawnSetting); /* frame interpolation */
    EFFECT_PACKET_FIELD(packet, xy) = center.packed.xy;
    EFFECT_PACKET_FIELD(packet, z) = (uint16_t)center.packed.z | 0x20000;
    EFFECT_PACKET_FIELD(packet, tex) = (size << 16) >> 1;
    EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
    packet += sizeof(EffectPacket) / sizeof(*packet);
    g_nextEffectPacket = packet;
}

extern ModelFunc g_electricBallStates[];

/* 0x800F29FC */
void UpdateElectricBall(Model *self)
{
    ENTITY_HANDLER(self, g_electricBallStates, state)(self);
}
