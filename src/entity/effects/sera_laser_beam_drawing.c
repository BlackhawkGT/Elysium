#include "frame_counter.h"
#include "ps1_libgte.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "model_part_transform_views.h"
#include "player_struct.h"
#include "libgte.h"
#include "packet_tags.h"
#include "sera_laser_beam.h"
#include "sky_effects.h"
#include <INLINE_C.H>

/* 0x800F14F8 */
void SeraLaserBeam_FollowParentPart(Model *self, SeraLaserBeamWork *data)
{
    PartPosition *partPosition;
    uint32_t angle;
    short heading;
    heading = self->rotation.heading - data->owner->rotation.heading;
    partPosition = GetModelPartPosition(data->owner, data->partIndex);
    angle = heading & ANGLE_MASK;
    self->position.components.x.value =
        (uint32_t)(partPosition->x + (data->partRadius * *(rcossin_tbl + angle * 2 + 1) >> 12)) << 16;
    self->position.components.y.value = (uint32_t)(partPosition->y + data->partHeight) << 16;
    self->position.components.z.value = (uint32_t)(partPosition->z + (data->partRadius * rcossin_tbl[angle * 2] >> 12))
                                        << 16;
}

#define g_sinCosPairs ((int16_t(*)[2])rcossin_tbl)

/* 0x800F0D64 */
void SeraLaserBeam_DrawBeam(Model *self, SeraLaserBeamWork *data)
{
    ModelPartMatrixCopy matrix;
    EntityMatrix transform;
    int viewPosition[4];
    PaddedShortVector points[3];
    uint32_t sxy[2];
    uint32_t sxy2[2];
    int otz;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *depthList;
    int i, j, shift, beamRadius, ringRadius;
    uint16_t startAngle, endAngle;
    uint32_t angle;
    int size;
    firstPacket = g_nextEffectPacket;
    size = data->timer * 8;
    firstPacket[1] = 0xf0ffffff;
    firstPacket[3] = 0x22000000;
    firstPacket[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    firstPacket[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x30000;
    firstPacket[5] = size << 16;
    firstPacket[0] = (g_frameCounter * 4 & 0x3f) << 16 | 0x4000;
    firstPacket += 6;
    size = data->timer * 4;
    firstPacket[1] = 0xf0ffffff;
    firstPacket[3] = 0x22000000;
    firstPacket[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    firstPacket[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x30000;
    firstPacket[5] = size << 16;
    firstPacket[0] = (g_frameCounter * 4 & 0x3f) << 16 | 0x4000;
    firstPacket += 6;
    g_nextEffectPacket = firstPacket;
    matrix.copy.v[0] = 4096;
    matrix.copy.v[1] = 0;
    matrix.copy.v[2] = 4096;
    matrix.copy.v[3] = 0;
    matrix.copy.v[4] = 4096;
    matrix.copy.v[5] = 0;
    matrix.copy.v[6] = 0;
    matrix.copy.v[7] = 0;
    points[0].x = self->rotation.pitch;
    points[0].y = data->owner->rotation.heading - self->rotation.heading - ANGLE_90;
    points[0].z = self->rotation.roll;
    RotMatrixZYX_gte(&points[0], &matrix.matrix);
    BeginFISeraLaserBeam(self, &points[0], data->timer, data->segmentCount); /* frame interpolation */
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&matrix.matrix);
    gte_rtir();
    gte_stclmv(&transform);
    gte_ldclmv(&matrix.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][1]);
    gte_ldclmv(&matrix.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][2]);
    points[0].x = self->position.components.x.parts.units;
    points[0].y = self->position.components.y.parts.units;
    points[0].z = self->position.components.z.parts.units;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&points[0]);
    gte_rtv0();
    gte_stlvnl(viewPosition);
    transform.translation[0] = g_viewMatrix.translation[0] + viewPosition[0];
    transform.translation[1] = g_viewMatrix.translation[1] + viewPosition[1];
    transform.translation[2] = g_viewMatrix.translation[2] + viewPosition[2];
    gte_SetRotMatrix(&transform);
    gte_SetTransMatrix(&transform);
    shift = 12 - g_mapScaleShift;
    beamRadius = data->timer + 4;
    ringRadius = data->timer * 4 + 8;
    points[2].y = 0;
    points[2].x = 0;
    packet = g_nextPacket;
    firstPacket = packet;
    for (i = 0; i < data->segmentCount; i++) {
        points[0].x = points[1].x = 0;
        points[0].y = points[1].y = 0;
        points[0].z = points[2].z = (i + 1) << 7;
        points[1].z = i << 7;
        gte_ldv3c(points);
        gte_rtpt();
        packet[1] = 0xe1000220;
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet += 2;
        gte_stsxy01c(sxy);
        gte_avsz3();
        gte_stszotz(&otz);
        angle = ((g_frameCounter << 6) % 5) * 273;
        for (j = 0; j < 3; j++, angle += 1365) {
            points[0].x = points[1].x = beamRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift;
            points[0].y = points[1].y = beamRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift;
            gte_ldv01c(points);
            CopyScreenPoint(&packet[2], &sxy[1]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &sxy[0]); /* frame interpolation */
            gte_rtpt();
            packet[1] = packet[3] = 0x3affff00;
            packet[5] = packet[7] = 0;
            gte_stsxy01c(sxy2);
            CopyScreenPoint(&packet[6], &sxy2[1]); /* frame interpolation */
            CopyScreenPoint(&packet[8], &sxy2[0]); /* frame interpolation */
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
        }
        points[0].z = points[1].z = points[2].z = i * 128 + (g_frameCounter * 32 & 0x7f);
        for (j = 0; j < 6; j++, packet += 7) {
            startAngle = g_seraLaserBeamRingAngles[j];
            endAngle = g_seraLaserBeamRingAngles[j + 1];
            points[0].x = ringRadius * g_sinCosPairs[startAngle & ANGLE_MASK][1] >> shift;
            points[0].y = ringRadius * g_sinCosPairs[startAngle & ANGLE_MASK][0] >> shift;
            points[1].x = ringRadius * g_sinCosPairs[endAngle & ANGLE_MASK][1] >> shift;
            points[1].y = ringRadius * g_sinCosPairs[endAngle & ANGLE_MASK][0] >> shift;
            gte_ldv3c(points);
            gte_rtpt();
            packet[1] = packet[3] = 0x32000000;
            packet[5] = 0xff3000;
            gte_stsxy3_g3(packet);
            packet[0] = PACKET_TAG(packet + 7, 6);
        }
        if (otz <= 0)
            otz = 1;
        depthList = g_orderingTable + otz;
        packet[-7] = *depthList | 0x6000000;
        *depthList = PACKET_LINK(firstPacket);
        firstPacket = packet;
    }
    g_nextPacket = packet;
    EndFISeraLaserBeam(); /* frame interpolation */
}
