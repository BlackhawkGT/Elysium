#include "angles.h"
#include "electric_ball.h"
#include "electric_ball_states.h"
#include "game_functions.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "scene_entity_functions.h"
#include "sera_particle_work.h"
#include "struct_copies.h"
#include "flicker_sprite.h"
#include "random.h"
#include "sine_cosine_table.h"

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
