#include "ps1_libgte.h"
#include "entity.h"
#include "game_functions.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_particle_work.h"
#include "sera_ray_drawing.h"
#include <INLINE_C.H>

/* 0x800EE348 */
void SeraBeamCharge_DrawRadiatingRays(Model *self, SeraParticleWork *data)
{
    int matrix[8];
    VECTOR viewPosition;
    uint32_t *firstPacket;
    int angle;
    int rightAngle;
    PaddedShortVector points[4];
    int outerLength;
    int j;
    int outerColor;
    int innerColor;
    int innerLength;
    int leftAngle;
    uint32_t *packet;
    int shift;
    int length;
    int i;
    int sortDepth;
    uint32_t *depthList;
    points[0] = SeraBeamCharge_GetPart7Point(self, data);
    SetRotMatrix(&g_viewMatrix);
    SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&points[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4))
        return;
    if (viewPosition.z < 48)
        return;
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
    firstPacket = packet = g_nextPacket;
    packet[1] = 0xe1000220;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    shift = 12 - g_mapScaleShift;
    points[2].z = viewPosition.z;
    points[1].z = viewPosition.z;
    points[0].z = viewPosition.z;
    for (i = 0; i < 32; i++) {
        if (--data->radii[i] == 0) {
            data->radii[i] = (NEXT_RANDOM2() & 0xf) + 16;
        }
        angle = data->angles[i];
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                leftAngle = angle - 0x10 & ANGLE_MASK;
                rightAngle = angle + 0x10 & ANGLE_MASK;
                innerColor = 0x10;
                outerColor = 0xff;
            } else {
                leftAngle = angle - 8 & ANGLE_MASK;
                rightAngle = angle + 8 & ANGLE_MASK;
                innerColor = 0x80808;
                outerColor = 0x404040;
            }
            length = data->lengths[i] * data->radii[i];
            innerLength = length - (length >> (2 - j));
            outerLength = length + (length >> (2 - j));
            points[2].x = (length * SERA_COS(angle) >> shift) + viewPosition.x;
            points[2].y = (length * SERA_SIN(angle) >> shift) + viewPosition.y;
            points[0].x = (length * SERA_COS(leftAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(leftAngle) >> shift) + viewPosition.y;
            points[1].x = (innerLength * SERA_COS(angle) >> shift) + viewPosition.x;
            points[1].y = (innerLength * SERA_SIN(angle) >> shift) + viewPosition.y;
            gte_ldv3c(points);
            packet[1] = packet[7] = 0x3a000000;
            gte_rtpt_b();
            packet[3] = innerColor;
            packet[5] = outerColor;
            gte_stsxy3_g3((struct POLY_G3 *)packet);
            points[0].x = (length * SERA_COS(rightAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(rightAngle) >> shift) + viewPosition.y;
            gte_ldv0(&points[0]);
            gte_rtps();
            packet[0] = PACKET_TAG(packet + 9, 8);
            gte_stsxy(packet + 8);
            points[0].x = (length * SERA_COS(leftAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(leftAngle) >> shift) + viewPosition.y;
            points[1].x = (outerLength * SERA_COS(angle) >> shift) + viewPosition.x;
            points[1].y = (outerLength * SERA_SIN(angle) >> shift) + viewPosition.y;
            gte_ldv3c(points);
            packet[10] = packet[0x10] = 0x3a000000;
            gte_rtpt_b();
            packet[0xc] = innerColor;
            packet[0xe] = outerColor;
            gte_stsxy3_g3((struct POLY_G3 *)(packet + 9));
            points[0].x = (length * SERA_COS(rightAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(rightAngle) >> shift) + viewPosition.y;
            gte_ldv0(&points[0]);
            gte_rtps();
            packet[9] = PACKET_TAG(packet + 0x12, 8);
            gte_stsxy(packet + 0x11);
            packet += 0x12;
        }
    }
    sortDepth = (viewPosition.z - (innerLength > outerLength ? innerLength : outerLength)) >> 2;
    if (sortDepth <= 0)
        sortDepth = 1;
    depthList = &g_orderingTable[sortDepth];
    packet[-9] = *depthList | 0x8000000;
    *depthList = PACKET_ADDRESS(firstPacket);
    g_nextPacket = packet;
}
