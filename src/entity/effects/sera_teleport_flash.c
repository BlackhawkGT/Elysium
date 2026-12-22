#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgte.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "random.h"
#include "sky_effects.h"
#include "ps1_libgte.h"
#include "timed_unit_drawing.h"
#include "units.h"
#include <INLINE_C.H>

typedef union ParticleQuadVertex {
    SVECTOR point;
    uint32_t words[2];
} ParticleQuadVertex;

/* 0x800F2B80 */
void SeraTeleportFlash_MotherZoneD_Init(Unit *self, CounterUnitData *data)
{
    data->timer = 40;
    DrawRandomParticleQuads(self, data);
    ++self->state;
}

/* 0x800F2BBC */
void SeraTeleportFlash_MotherZoneD_DrawUntilDone(Unit *self, CounterUnitData *data)
{
    --data->timer;
    if ((short)data->timer != 0) {
        DrawRandomParticleQuads(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800F2C08 */
void DrawRandomParticleQuads(Unit *self, CounterUnitData *data)
{
    ModelPartMatrixCopy identity;
    MATRIX combined;
    VECTOR translated;
    ParticleQuadVertex inner;
    SVECTOR outer;
    uint32_t screen[2];
    int depth;
    uint32_t *packet = g_nextPacket;
    uint32_t *bucket;
    uint32_t brightness, color, shade, randomAngle, randomWidth, randomColor, randomHeight;
    int shift, i, angle, nextAngle, width;
    int innerRadius, middleRadius, outerRadius;
    identity.copy.v[0] = 4096;
    identity.copy.v[1] = 0;
    identity.copy.v[2] = 4096;
    identity.copy.v[3] = 0;
    identity.copy.v[4] = 4096;
    identity.copy.v[5] = 0;
    identity.copy.v[6] = 0;
    identity.copy.v[7] = 0;
    inner.words[0] = 0;
    inner.words[1] = 0;
    RotMatrixZYX_gte(&inner.point, &identity.matrix);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&identity.matrix.rotation[0][0]);
    gte_rtir();
    gte_stclmv(&combined.rotation[0][0]);
    gte_ldclmv(&identity.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&combined.rotation[0][1]);
    gte_ldclmv(&identity.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&combined.rotation[0][2]);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&self->position);
    gte_rtv0();
    gte_stlvnl(&translated);
    combined.translation[0] = g_viewMatrix.translation[0] + translated.x;
    combined.translation[1] = g_viewMatrix.translation[1] + translated.y;
    combined.translation[2] = g_viewMatrix.translation[2] + translated.z;
    gte_SetRotMatrix(&combined);
    gte_SetTransMatrix(&combined);
    shift = 12 - g_mapScaleShift;
    brightness = (int16_t)data->timer;
    brightness = brightness | (brightness << 8) | (brightness << 16);
    inner.point.y = 0;
    innerRadius = 128;
    middleRadius = 160;
    outerRadius = 192;
    BeginFIRayBurst(self, (int16_t)data->timer); /* frame interpolation */
    for (i = 0; i < 192; i++) {
        randomAngle = NEXT_RANDOM2();
        randomWidth = NEXT_RANDOM2();
        randomColor = NEXT_RANDOM2();
        color = g_particleQuadColors[randomColor & 7];
        randomHeight = NEXT_RANDOM2();
        outer.y = -384 - (randomHeight & 0x7f);
        angle = randomAngle & ANGLE_MASK;
        inner.point.x = innerRadius * *(rcossin_tbl + angle * 2 + 1) >> shift;
        inner.point.z = innerRadius * rcossin_tbl[angle * 2] >> shift;
        width = (randomWidth & 0x7f) + 32;
        nextAngle = (angle + width) & ANGLE_MASK;
        AddFIRayBurstRay(angle, nextAngle, color, outer.y); /* frame interpolation */
        gte_ldv0(&inner);
        gte_rtps();
        packet[1] = 0xe1000220;
        packet[0] = PACKET_TAG(packet + 2, 1);
        gte_stsxy(&screen[0]);
        inner.point.x = innerRadius * *(rcossin_tbl + nextAngle * 2 + 1) >> shift;
        inner.point.z = innerRadius * rcossin_tbl[nextAngle * 2] >> shift;
        gte_ldv0(&inner);
        gte_rtps();
        shade = brightness & color;
        packet[3] = packet[5] = (shade << 1) | 0x3a000000;
        gte_stsxy(&screen[1]);
        CopyScreenPoint(&packet[4], &screen[0]); /* frame interpolation */
        CopyScreenPoint(&packet[6], &screen[1]); /* frame interpolation */
        outer.x = middleRadius * *(rcossin_tbl + angle * 2 + 1) >> shift;
        outer.z = middleRadius * rcossin_tbl[angle * 2] >> shift;
        gte_ldv0(&outer);
        gte_rtps();
        packet[7] = packet[9] = shade;
        gte_stsxy(&screen[0]);
        outer.x = middleRadius * *(rcossin_tbl + nextAngle * 2 + 1) >> shift;
        outer.z = middleRadius * rcossin_tbl[nextAngle * 2] >> shift;
        gte_ldv0(&outer);
        gte_rtps();
        packet[2] = PACKET_TAG(packet + 11, 8);
        gte_stsxy(&screen[1]);
        (CopyScreenPoint(&packet[8], &screen[0]), CopyScreenPoint(&packet[13], &screen[0])); /* frame interpolation */
        (CopyScreenPoint(&packet[10], &screen[1]), CopyScreenPoint(&packet[15], &screen[1])); /* frame interpolation */
        outer.y <<= 1;
        outer.x = outerRadius * *(rcossin_tbl + angle * 2 + 1) >> shift;
        outer.z = outerRadius * rcossin_tbl[angle * 2] >> shift;
        gte_ldv0(&outer);
        gte_rtps();
        shade |= 0x3a000000;
        packet[12] = packet[14] = shade;
        gte_stsxy(&screen[0]);
        outer.x = outerRadius * *(rcossin_tbl + nextAngle * 2 + 1) >> shift;
        outer.z = outerRadius * rcossin_tbl[nextAngle * 2] >> shift;
        gte_ldv0(&outer);
        gte_rtps();
        packet[16] = packet[18] = 0;
        gte_stsxy(&screen[1]);
        CopyScreenPoint(&packet[17], &screen[0]); /* frame interpolation */
        CopyScreenPoint(&packet[19], &screen[1]); /* frame interpolation */
        gte_stszotz(&depth);
        if (depth <= 0)
            depth = 1;
        bucket = g_orderingTable + depth;
        packet[11] = *bucket | 0x8000000;
        *bucket = PACKET_LINK(packet);
        packet += 20;
    }
    g_nextPacket = packet;
    EndFIRayBurst(); /* frame interpolation */
}

extern CounterUnitFunc g_seraTeleportFlashMotherZoneDStates[];

/* 0x800F2B44 */
void UpdateSeraTeleportFlash_MotherZoneD(Unit *self)
{
    g_seraTeleportFlashMotherZoneDStates[self->state](self, COUNTER_UNIT_DATA(self));
}
