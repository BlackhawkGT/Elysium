#include "ps1_libgte.h"
#include "ripple_spark_drawing.h"
#include <INLINE_C.H>

/* 0x800F8B70 */
void RippleWeaponEffect_DrawSparkBurst(Unit *self)
{
    uint32_t i;
    uint32_t matrix[8];
    int viewPosition[4];
    SVECTOR points[4];
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *nextPacket;
    int shift;
    int radius;
    int innerRadius;
    int outerRadius;
    uint32_t angle;
    uint32_t leftAngle;
    uint32_t rightAngle;
    int depth;
    uint32_t *nextPair;
    uint32_t *orderingTableLink;
    uint8_t *rays;

    rays = (uint8_t *)&self->data;
    if (self->state == 0) {
        for (i = 0; i < 8; i++) {
            *(rays + i + 8) = (uint8_t)NEXT_RANDOM2() & 0x3f;
            *(rays + i) = (uint8_t)NEXT_RANDOM2() & 0x3f;
        }
        self->spawn.settings.spawnSetting4 = 9;
        self->state++;
    }
    if (--(*(signed char *)&self->spawn.settings.spawnSetting4) == 0) {
        RemoveUnit(self);
        return;
    }
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    SetRotMatrix(&g_viewMatrix);
    SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&self->position);
    gte_rt();
    gte_stlvnl(viewPosition);
    if (viewPosition[2] > (int)(g_pointDrawDistance * 4) || viewPosition[2] < 48)
        return;
    shift = 12 - g_mapScaleShift;
    firstPacket = packet = g_nextPacket;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    SetRotMatrix((MATRIX *)matrix);
    SetTransMatrix((MATRIX *)matrix);
    packet[2] = 0;
    nextPacket = packet + 3;
    packet[1] = 0xe1000220;
    packet[0] = PACKET_TAG(nextPacket, 2);
    packet = nextPacket;
    points[0].z = points[1].z = points[2].z = (short)viewPosition[2];
    for (i = 0; i < 8; i++, packet = nextPair) {
        angle = rays[i] << 6;
        leftAngle = (angle - 16) & ANGLE_MASK;
        rightAngle = (angle + 16) & ANGLE_MASK;
        radius = rays[i + 8] * (signed char)self->spawn.settings.spawnSetting4;
        innerRadius = radius - (radius >> 2);
        outerRadius = radius + (radius >> 2);
        points[2].x = (short)((radius * TC(angle)) >> shift) + viewPosition[0];
        points[2].y = (short)((radius * TS(angle)) >> shift) + viewPosition[1];
        points[0].x = (short)((radius * TC(leftAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(leftAngle)) >> shift) + viewPosition[1];
        points[1].x = (short)((innerRadius * TC(angle)) >> shift) + viewPosition[0];
        points[1].y = (short)((innerRadius * TS(angle)) >> shift) + viewPosition[1];
        gte_ldv3c(points);
        packet[1] = packet[7] = 0x3a000000;
        gte_rtpt_b();
        packet[3] = 0xc1808;
        packet[5] = 0x404040;
        gte_stsxy3_g3((struct POLY_G3 *)packet);
        points[0].x = (short)((radius * TC(rightAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(rightAngle)) >> shift) + viewPosition[1];
        gte_ldv0(points);
        gte_rtps();
        packet[0] = PACKET_TAG(packet + 9, 8);
        gte_stsxy((unsigned short *)(packet + 8));
        points[0].x = (short)((radius * TC(leftAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(leftAngle)) >> shift) + viewPosition[1];
        points[1].x = (short)((outerRadius * TC(angle)) >> shift) + viewPosition[0];
        points[1].y = (short)((outerRadius * TS(angle)) >> shift) + viewPosition[1];
        gte_ldv3c(points);
        packet[10] = packet[0x10] = 0x3a000000;
        gte_rtpt_b();
        packet[0xc] = 0xc1808;
        packet[0xe] = 0x404040;
        gte_stsxy3_g3((struct POLY_G3 *)(packet + 9));
        points[0].x = (short)((radius * TC(rightAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(rightAngle)) >> shift) + viewPosition[1];
        gte_ldv0(points);
        gte_rtps();
        nextPair = packet + 0x12;
        packet[9] = PACKET_TAG(nextPair, 8);
        gte_stsxy((unsigned short *)(packet + 0x11));
    }
    depth = (viewPosition[2] - ((innerRadius > outerRadius ? innerRadius : outerRadius) >> 1)) >> 2;
    if (depth <= 0)
        depth = 1;
    orderingTableLink = &g_orderingTable[depth];
    packet[-9] = *orderingTableLink | 0x8000000;
    *orderingTableLink = PACKET_ADDRESS(firstPacket);
    g_nextPacket = packet;
}
