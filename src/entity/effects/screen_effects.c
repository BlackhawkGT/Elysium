#include "entity.h"
#include "effects_small.h"
#include "random.h"
#include "angles.h"
#include "scalar_types.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "electric_arc.h"
#include "screen_fade_tasks.h"
#include "draw_env.h"

/* 0x800F6928 */
void SmallEffect_InitElectricArc(SmallEntity *self)
{
    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    data->extra.streak.angle = NEXT_RANDOM2() & ANGLE_MASK;
    data->extra.streak.length = (*(uint16_t *)self->spawn.owner * ((NEXT_RANDOM2() & 0x3f) + 160) >> 8) + 1;
    data->extra.streak.timer = 8;
    self->state++;
}

/* The color word of a semi-transparent gouraud quad, where red and green are a / 8 and blue is b / 8. */
#define ELECTRIC_ARC_COLOR(a, b)                                                             \
    (0x3a000000 + ((((uint32_t)b >> 3) & 0xff) << 16) + ((((uint32_t)a >> 3) & 0xff) << 8) + \
     (((uint32_t)a >> 3) & 0xff))

/* 0x800F69B4 */
void SmallEffect_DrawElectricArc(SmallEntity *self)
{
    ElectricArcPoints arc;
    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    uint32_t *firstPacket;
    int length;
    uint32_t *packet;
    int radius;
    int16_t angle;
    int16_t sparkAngle;
    int sparks;
    int16_t spread;
    uint32_t scaledX;
    uint32_t scaledY;
    int16_t timeLeft;
    int16_t pointAngle;
    uint32_t maxLength;
    uint32_t edgeColor;
    uint32_t coreColor;
    maxLength = *(uint16_t *)self->spawn.owner;
    if (maxLength == 0) {
        RemoveSmallEntity(self);
        return;
    }
    if (maxLength < data->extra.streak.length) {
        NEXT_RANDOM2();
        data->extra.streak.length = (maxLength * (160 + (g_randomSeed & 0x3f)) >> 8) + 1;
    }
    length = ProjectRenderVector(&self->position.x, data->extra.streak.length, &data->extra.streak.distance);
    if (length > 0) {
        packet = g_nextPacket;
        firstPacket = packet;
        packet[1] = 0xe1000220;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        radius = length >> 2;
        angle = ((NEXT_RANDOM2() & 0xff) + data->extra.streak.angle - 128) & ANGLE_MASK;
        NEXT_RANDOM2();
        TransformPlayerRenderVector(&self->position.x, &arc.base.x);
        arc.points[0].point.x = arc.points[1].point.x = arc.points[2].point.x = arc.points[3].point.x =
            radius * *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) / 4096 + arc.base.x;
        arc.points[0].point.y = arc.points[1].point.y = arc.points[2].point.y = arc.points[3].point.y =
            radius * rcossin_tbl[(angle & ANGLE_MASK) * 2] / 4096 + arc.base.y;
        while (radius < length) {
            /* From here on maxLength holds the nearness to the camera, 0 to 96. */
            maxLength = (g_drawDistance - data->extra.streak.distance) * 96 / g_drawDistance;
            timeLeft = data->extra.streak.timer;
            edgeColor = ELECTRIC_ARC_COLOR(maxLength * timeLeft, (maxLength + 32) * timeLeft);
            packet[5] = 0x3a000000;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet[1] = 0x3a000000;
            packet[7] = edgeColor;
            packet[3] = edgeColor;
            coreColor = ELECTRIC_ARC_COLOR((maxLength + 64) * timeLeft, (maxLength + 96) * timeLeft);
            packet[2] = arc.points[0].word;
            packet[4] = arc.points[1].word;
            packet[9] = PACKET_TAG(packet + 18, 8);
            packet[16] = coreColor;
            packet[12] = coreColor;
            packet[14] = coreColor;
            packet[10] = coreColor;
            packet[11] = arc.points[1].word;
            packet[13] = arc.points[2].word;
            packet[18] = PACKET_TAG(packet + 27, 8);
            packet[23] = edgeColor;
            packet[19] = edgeColor;
            packet[21] = packet[25] = 0;
            packet[20] = arc.points[2].word;
            packet[22] = arc.points[3].word;
            radius += (length * ((NEXT_RANDOM2() & 0x7f) + 64) >> 11) + 1;
            angle += (NEXT_RANDOM2() & 0x7f) - 64;
            spread = NEXT_RANDOM2() & 3;
            pointAngle = angle - (spread << 2) - 0x40 & ANGLE_MASK;
            arc.points[0].point.x = radius * *(rcossin_tbl + (pointAngle & ANGLE_MASK) * 2 + 1) / 4096 + arc.base.x;
            arc.points[0].point.y = radius * rcossin_tbl[(pointAngle & ANGLE_MASK) * 2] / 4096 + arc.base.y;
            packet[6] = arc.points[0].word;
            pointAngle = angle - spread & ANGLE_MASK;
            arc.points[1].point.x = radius * *(rcossin_tbl + (pointAngle & ANGLE_MASK) * 2 + 1) / 4096 + arc.base.x;
            arc.points[1].point.y = radius * rcossin_tbl[(pointAngle & ANGLE_MASK) * 2] / 4096 + arc.base.y;
            packet[8] = arc.points[1].word;
            pointAngle = angle + spread & ANGLE_MASK;
            packet[15] = arc.points[1].word;
            arc.points[2].point.x = radius * *(rcossin_tbl + (pointAngle & ANGLE_MASK) * 2 + 1) / 4096 + arc.base.x + 1;
            arc.points[2].point.y = radius * rcossin_tbl[(pointAngle & ANGLE_MASK) * 2] / 4096 + arc.base.y + 1;
            packet[17] = arc.points[2].word;
            pointAngle = angle + (spread << 2) + 0x40 & ANGLE_MASK;
            packet[24] = arc.points[2].word;
            arc.points[3].point.x = radius * *(rcossin_tbl + (pointAngle & ANGLE_MASK) * 2 + 1) / 4096 + arc.base.x + 1;
            arc.points[3].point.y = radius * rcossin_tbl[(pointAngle & ANGLE_MASK) * 2] / 4096 + arc.base.y + 1;
            packet[26] = arc.points[3].word;
            HookCornersMadeFrom(packet, 15, &arc.base); /* frame interpolation */
            HookCornersMadeFrom(packet + 9, 15, &arc.base); /* frame interpolation */
            HookCornersMadeFrom(packet + 18, 15, &arc.base); /* frame interpolation */
            packet += 27;
            if (radius >= length || (NEXT_RANDOM2() & 7) == 0) {
                sparks = 4;
                pointAngle = spread | ANGLE_270;
                do {
                    arc.center.point.x = (arc.points[1].point.x + arc.points[2].point.x) >> 1;
                    arc.center.point.y = (arc.points[1].point.y + arc.points[2].point.y) >> 1;
                    packet[0] = PACKET_TAG(packet + 9, 8);
                    packet[1] = packet[3] = packet[5] = edgeColor;
                    packet[7] = 0x10101;
                    packet[9] = PACKET_TAG(packet + 18, 8);
                    packet[10] = edgeColor;
                    packet[12] = packet[14] = 0x100808;
                    packet[16] = 0x10101;
                    packet[2] = packet[11] = arc.center.word;
                    scaledX = radius * *(rcossin_tbl + pointAngle * 2 + 1);
                    scaledY = radius * rcossin_tbl[pointAngle * 2];
                    packet[4] = (uint16_t)((scaledX >> 19) + arc.center.point.x) |
                                ((arc.center.point.y + (scaledY >> 19)) << 16);
                    packet[13] = (uint16_t)(arc.center.point.x + (scaledX >> 18)) |
                                 ((arc.center.point.y + (scaledY >> 18)) << 16);
                    scaledX = radius * *(rcossin_tbl + (spread | ANGLE_90) * 2 + 1);
                    scaledY = radius * rcossin_tbl[(spread | ANGLE_90) * 2];
                    packet[6] = (uint16_t)((scaledX >> 19) + arc.center.point.x) |
                                ((arc.center.point.y + (scaledY >> 19)) << 16);
                    packet[15] = (uint16_t)(arc.center.point.x + (scaledX >> 18)) |
                                 ((arc.center.point.y + (scaledY >> 18)) << 16);
                    sparkAngle = ANGLE_MASK & NEXT_RANDOM2();
                    scaledY = radius * rcossin_tbl[sparkAngle * 2];
                    scaledX = radius * *(rcossin_tbl + sparkAngle * 2 + 1);
                    packet[8] = (uint16_t)(arc.center.point.x + (scaledX >> 15)) |
                                ((arc.center.point.y + (scaledY >> 15)) << 16);
                    packet[17] = (uint16_t)(arc.center.point.x + (scaledX >> 14)) |
                                 ((arc.center.point.y + (scaledY >> 14)) << 16);
                    HookCornersMadeFrom(packet, 15, &arc.base); /* frame interpolation */
                    HookCornersMadeFrom(packet + 9, 15, &arc.base); /* frame interpolation */
                    packet += 18;
                } while (--sparks);
            }
        }
        addPrims(&g_currentDrawBuffer->orderingTable[2], firstPacket, packet - 9);
        g_nextPacket = packet;
    }
    if (--data->extra.streak.timer) {
        return;
    }
    RemoveSmallEntity(self);
}

extern SmallEntityFunc g_smallEffectStates[];

/* 0x800F68EC */
void UpdateSmallEffect(SmallEntity *self)
{
    g_smallEffectStates[self->state](self);
}
