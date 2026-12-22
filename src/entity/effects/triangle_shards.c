#include "common_entity_dispatchers.h"
#include "entity.h"
#include "flat_triangle_drawing.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "ground_debris.h"
#include "libgpu.h"
#include "libgte.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "sky_effects.h"
#include "ps1_libgpu.h"
#include "struct_copies.h"
#include <INLINE_C.H>

extern UnitFunc g_groundDebrisStates[];

/* 0x800F2BF8 */
void UpdateGroundDebris(Unit *self)
{
    g_groundDebrisStates[self->state](self);
}

/* 0x800F8D68 */
void GroundDebris_FallFar(Unit *self)
{
    GROUND_DEBRIS(self).height += GROUND_DEBRIS(self).verticalSpeed;
    GROUND_DEBRIS(self).verticalSpeed += 64;
    if ((short)GROUND_DEBRIS(self).verticalSpeed > 1024) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F8DA8 */
void GroundDebris_FallShort(Unit *self)
{
    GROUND_DEBRIS(self).height += GROUND_DEBRIS(self).verticalSpeed;
    GROUND_DEBRIS(self).verticalSpeed += 64;
    if ((short)GROUND_DEBRIS(self).verticalSpeed > 64) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F2C34 */
void GroundDebris_Init(Unit *self)
{
    GroundDebrisStyle *style;
    GroundDebrisPoints *points;
    int16_t *xVelocities;
    int angle;
    PaddedShortVector start;
    LongVector rotated;
    int i;

    points = (GroundDebrisPoints *)&self->data;
    ENTITY_START_STATE(self, 1);
    style = &g_groundDebrisStyles[self->variant];
    self->step = style->step;
    angle = self->extra.heading;
    start = *(PaddedShortVector *)&self->position;
    xVelocities = GROUND_DEBRIS(self).xVelocity;
    for (i = 0; i < 2; i++) {
        points->pointX[i] = start.x;
        points->pointZ[i] = start.z;
        RotateVectorY(&rotated, angle + (NEXT_RANDOM2() & 0x3f) * 16, 0, 0,
                      -(style->scatterSpeed + (NEXT_RANDOM2() & 0x7f)));
        xVelocities[i] = rotated.x >> 16;
        points->zVelocity[i] = rotated.z >> 16;
        points->shape[i] = NEXT_RANDOM2() & 3;
    }
    GROUND_DEBRIS(self).height <<= 4;
    GROUND_DEBRIS(self).verticalSpeed = style->verticalSpeed;
    points->pitch = 0;
    points->yaw = 0;
}

/* 0x800F2DDC */
void GroundDebris_MoveAndDraw(Unit *self)
{
    GroundDebrisPoints *points = (GroundDebrisPoints *)&self->data;
    GroundDebrisStyle *style;
    DebrisShardCorner *triangles;
    uint32_t angles;
    uint32_t color;
    short point[3];

    style = &g_groundDebrisStyles[self->variant];
    points->pointX[0] += GROUND_DEBRIS(self).xVelocity[0];
    points->pointZ[0] += points->zVelocity[0];
    points->pointX[1] += GROUND_DEBRIS(self).xVelocity[1];
    points->pointZ[1] += points->zVelocity[1];
    points->pitch = (points->pitch + style->pitchStep) & 0x3f;
    points->yaw = (points->yaw + style->yawStep) & 0x3f;
    g_groundDebrisSteps[self->step](self);
    triangles = g_groundDebrisShapes[style->shape];
    angles = (uint32_t)points->yaw << 16 | points->pitch;
    color = self->spawn.spawnSettings;
    point[0] = points->pointX[0];
    point[1] = GROUND_DEBRIS(self).height >> 4;
    point[2] = points->pointZ[0];
    DrawRotatedFlatTriangle(point, angles, color, triangles + points->shape[0] * 3);
    point[0] = points->pointX[1];
    point[2] = points->pointZ[1];
    FIPointPiece(1, 0); /* frame interpolation */
    DrawRotatedFlatTriangle(point, angles, color, triangles + points->shape[1] * 3);
}

/* 0x800F2350 */
void DrawRotatedFlatTriangle(const int16_t *position, uint32_t angles, uint32_t color, const DebrisShardCorner *offsets)
{
    uint32_t *packet;
    int x, y, z, depth, screenZ;
    uint32_t pitch;
    int radius, sinAngle, cosAngle, sinPitch, cosPitch, a;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    packet = g_nextPacket;
    x = position[0];
    y = position[1];
    z = position[2];
    pitch = angles & 0xFFFF;
    angles >>= 16;
    g_workPoint.point.x = x;
    g_workPoint.point.y = y;
    g_workPoint.point.z = z;
    gte_ldv0(&g_workPoint.point);
    gte_rt();
    gte_stlvnl(&g_workVector);
    screenZ = g_workVector.z;
    if (screenZ <= g_drawDistance * 4 && screenZ >= 192) {
        GPU_PACKET_FIELD(packet, POLY_F3, tag) = 0x4000000;
        GPU_PACKET_FIELD(packet, POLY_F3, r0) = (color & 0xFFFFFF) | 0x20000000;
        if ((int)color >= 0) {
            GPU_PACKET_FIELD(packet, POLY_F3, r0) |= 0x2000000;
        }
        radius = offsets->radius;
        a = (offsets->angleOffset + (signed char)angles) & 0x3F;
        sinAngle = g_sinTable64[a];
        cosAngle = g_cosTable64[a];
        a = (offsets->pitchOffset + (signed char)pitch) & 0x3F;
        sinPitch = g_sinTable64[a];
        cosPitch = g_cosTable64[a];
        g_workPoint.point.x += ((radius * cosAngle * cosPitch) >> 24);
        g_workPoint.point.y += ((radius * sinAngle) >> 12);
        g_workPoint.point.z += ((radius * sinPitch) >> 12);
        gte_ldv0(&g_workPoint.point);
        offsets++;
        radius = offsets->radius;
        a = (offsets->angleOffset + (signed char)angles) & 0x3F;
        sinAngle = g_sinTable64[a];
        cosAngle = g_cosTable64[a];
        a = (offsets->pitchOffset + (signed char)pitch) & 0x3F;
        sinPitch = g_sinTable64[a];
        cosPitch = g_cosTable64[a];
        g_workPoint.point.x = x + ((radius * cosAngle * cosPitch) >> 24);
        g_workPoint.point.y = y + ((radius * sinAngle) >> 12);
        g_workPoint.point.z = z + ((radius * sinPitch) >> 12);
        gte_ldv1(&g_workPoint.point);
        offsets++;
        radius = offsets->radius;
        a = (offsets->angleOffset + (signed char)angles) & 0x3F;
        sinAngle = g_sinTable64[a];
        cosAngle = g_cosTable64[a];
        a = (offsets->pitchOffset + (signed char)pitch) & 0x3F;
        sinPitch = g_sinTable64[a];
        cosPitch = g_cosTable64[a];
        g_workPoint.point.x = x + ((radius * cosAngle * cosPitch) >> 24);
        g_workPoint.point.y = y + ((radius * sinAngle) >> 12);
        g_workPoint.point.z = z + ((radius * sinPitch) >> 12);
        gte_ldv2(&g_workPoint.point);
        gte_rtpt();
        gte_stsxy3_f3(packet);
        gte_avsz3();
        gte_stszotz(&depth);
        AddPrim(g_orderingTable + depth, packet);
        packet += 5;
        if ((int)color >= 0) {
            setDrawTPage(packet, 0, 1, (color >> 19) & 0x60);
            addPrims(g_orderingTable + depth, packet, packet);
            g_nextPacket = packet + 2;
        } else {
            g_nextPacket = packet;
        }
    }
}
