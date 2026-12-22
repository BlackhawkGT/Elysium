#include "angles.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "electric_ball_states.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "flicker_sprite.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_particle_work.h"
#include "sine_cosine_table.h"
#include "sound_names.h"
#include "struct_copies.h"

extern ModelFunc g_electricBallStates[];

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

/* 0x800F29FC */
void UpdateElectricBall(Model *self)
{
    ENTITY_HANDLER(self, g_electricBallStates, state)(self);
}

/* 0x800EC380 */
void ElectricBall_InitGlow(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 31;
    data->particleSetting = 1;
    if (self->variant == 0) {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 64;
            data->lengths[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        }
        DrawElectricBallGlow(self, data);
    } else {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
            data->lengths[i] = (NEXT_RANDOM2() & 0x7f) - 64;
        }
        DrawElectricBallGlowPolys(self, data);
    }
    self->state++;
}

/* 0x800EC544 */
void ElectricBall_GlowThenArc(Model *self, SeraParticleWork *data)
{
    PaddedShortVector midpoint;
    uint32_t i;
    uint32_t random;
    if (data->owner->subPhase == 0) {
        RemoveModel(self);
        return;
    }
    --data->timeLeft;
    if (data->timeLeft != 0) {
        if (self->variant == 0)
            DrawElectricBallGlow(self, data);
        else
            DrawElectricBallGlowPolys(self, data);
        return;
    }
    if (self->variant == 0) {
        midpoint = GetElectricBallPartsMidpoint(self, data);
        self->position.components.x.value = midpoint.x << 16;
        self->position.components.y.value = midpoint.y << 16;
        self->position.components.z.value = midpoint.z << 16;
        for (i = 0; i < 32; i++) {
            random = NEXT_RANDOM2();
            data->angles[i] = ((i << 7) + (random & 0x7f)) & 0xfff;
            random = NEXT_RANDOM2();
            data->radii[i] = (random & 0x7f) + 32;
            random = NEXT_RANDOM2();
            data->lengths[i] = (random & 0x7f) - 64;
        }
        data->timeLeft = 4;
        DrawElectricBallLines(self, data);
        ++self->state;
        return;
    }
    RemoveModel(self);
}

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

/* 0x800ECA70 */
void DrawElectricBallGlowPolys(Model *self, SeraParticleWork *data)
{
    uint16_t depth;
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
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
    center = GetElectricBallPartsMidpoint(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) >= 0) {
        scale = ProjectRenderVector(&center.x, 1024, (short *)&depth);
        if (scale != 0) {
            depth -= 8;
            if ((int16_t)depth <= 0) {
                depth = 1;
            }
            firstPacket = g_nextPacket;
            packet = firstPacket;
            shade = (256 - (data->timeLeft << 3)) >> 2;
            GPU_PACKET_FIELD(firstPacket, DR_TPAGE, code[0]) = 0xe1000240;
            GPU_PACKET_FIELD(firstPacket, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            color = shade | 0x32000000 | (shade << 8) | (shade << 16);
            i = 0;
            do {
                data->angles[i] += data->lengths[i] << 1;
                angle = data->angles[i] & ANGLE_MASK;
                spread = data->radii[i];
                halfWidth = (160 - spread) * 3 >> 2;
                leftAngle = (angle - halfWidth) & ANGLE_MASK;
                rightAngle = (angle + halfWidth) & ANGLE_MASK;
                length = scale * spread * (40 - data->timeLeft) >> 12;
                GPU_PACKET_FIELD(packet, POLY_G3, r0) = color;
                GPU_PACKET_FIELD(packet, POLY_G3, r2) = 0;
                GPU_PACKET_FIELD(packet, POLY_G3, r1) = 0;
                GPU_PACKET_FIELD(packet, POLY_G3, x0) = *(uint32_t *)&screen;
                point.x = (length * *(rcossin_tbl + leftAngle * 2 + 1) >> 12) + screen.x;
                point.y = (length * rcossin_tbl[leftAngle * 2] >> 12) + screen.y;
                GPU_PACKET_FIELD(packet, POLY_G3, x1) = *(uint32_t *)&point;
                point.x = (length * *(rcossin_tbl + rightAngle * 2 + 1) >> 12) + screen.x;
                point.y = (length * rcossin_tbl[rightAngle * 2] >> 12) + screen.y;
                GPU_PACKET_FIELD(packet, POLY_G3, x2) = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 7, &screen); /* frame interpolation */
                GPU_PACKET_FIELD(packet, POLY_G3, tag) =
                    PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), GPU_PACKET_WORDS(POLY_G3) - 1);
                i++;
                packet += GPU_PACKET_WORDS(POLY_G3);
            } while (i < 32);
            g_nextPacket = packet;
            depthList = g_orderingTable + (int16_t)depth;
            GPU_PACKET_FIELD(packet - GPU_PACKET_WORDS(POLY_G3), POLY_G3, tag) = *depthList | 0x6000000;
            *depthList = PACKET_ADDRESS(firstPacket);
        }
    }
}

/* 0x800F37A0 */
void ElectricBall_Burst(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int i;
    uint32_t color;
    TimedPoint *sparks;
    uint32_t *packet;
    int pitch, heading, speed;
    int reach, rise, x, angles;

    sparks = ELECTRIC_BALL_SPARKS(self);
    switch (self->phase) {
        case 0: {
            int remaining = 16;
            do {
                remaining--;
                sparks[remaining].x = self->position.components.x.parts.units;
                sparks[remaining].y = self->position.components.y.parts.units;
                sparks[remaining].z = self->position.components.z.parts.units;
                sparks[remaining].t = NEXT_RANDOM2() & 0x3f3f;
            } while (remaining != 0);
            self->velocity.z = 32;
            self->spawn.settings.spawnSetting = 8;
            self->phase = 1;
        }
        case 1:
            if (--*(signed char *)&self->spawn.settings.spawnSetting == 0) {
                self->phase = 2;
            }
            break;
        case 2:
            RemoveModel(self);
            return;
    }
    GetElectricBallBlinkColor(&color, (signed char)self->spawn.settings.spawnSetting, self->variant);
    packet = g_nextEffectPacket;
    i = 16;
    do {
        i--;
        angles = (uint16_t)sparks[i].t;
        pitch = (angles & 0x3f00) >> 2;
        heading = (angles & 0x3f) * 64;
        speed = self->velocity.z;
        rise = speed * rcossin_tbl[(pitch & ANGLE_MASK) * 2] >> 12;
        reach = (speed * (rcossin_tbl + 1)[(pitch & ANGLE_MASK) * 2]) >> 12;
        x = reach * rcossin_tbl[(heading & ANGLE_MASK) * 2] >> 12;
        reach = reach * (rcossin_tbl + 1)[(heading & ANGLE_MASK) * 2] >> 12;
        sparks[i].y += rise;
        sparks[i].x += x;
        sparks[i].z += reach;
        EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
        EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
        EFFECT_PACKET_FIELD(packet, xy) = *(uint32_t *)&sparks[i].x;
        EFFECT_PACKET_FIELD(packet, z) = (uint16_t)sparks[i].z | 0x20000;
        EFFECT_PACKET_FIELD(packet, tex) = 0x200000;
        EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
        packet += sizeof(EffectPacket) / sizeof(uint32_t);
        EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
        EFFECT_PACKET_FIELD(packet, mode) = 0x22000000;
        EFFECT_PACKET_FIELD(packet, xy) = *(uint32_t *)&sparks[i].x;
        EFFECT_PACKET_FIELD(packet, z) = (uint16_t)sparks[i].z | 0x20000;
        EFFECT_PACKET_FIELD(packet, tex) = 0x100000;
        EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
        packet += sizeof(EffectPacket) / sizeof(uint32_t);
    } while (i != 0);
    g_nextEffectPacket = packet;
}

/* 0x800EC344 */
void UpdateElectricBall_Variant1(Model *self)
{
    ((ParticleAction2 *)g_electricBallVariant1States)[self->state]((uint8_t *)self, (uint8_t *)&self->rotation);
}
