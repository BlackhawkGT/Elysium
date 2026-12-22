#include "angles.h"
#include "camera_orbit.h"
#include "draw_env.h"
#include "effect_ellipse.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_variant_dispatch.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "model_part_group.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "quad_drawing.h"
#include "random.h"
#include "scalar_types.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "stage_52_effects.h"
#include "stage_sparks.h"
#include "units.h"
#include "world_functions.h"
#include <INLINE_C.H>

#define TS(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2)
#define TC(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2 + 1)

/* 0x800EBE0C */
void Stage52Unit_DrawGlowAtPlayer(Unit *self)
{
    int matrix[8];
    ScatterUnitData *shape;
    QuadDrawing *quad;
    uint32_t *packet;
    int fade;
    int halfHeight;
    int i;
    int k;

    quad = &quadDrawing;
    shape = SCATTER_UNIT_DATA(self);
    switch (self->state) {
        case 0:
            ENTITY_START_STATE(self, 1);
            ZeroWordRange(shape, &self->data.words[3]);
            shape->driftX = (signed char)self->spawn.settings.spawnSetting2 << 2;
            shape->spinZ = (signed char)self->spawn.settings.spawnSetting3 << 2;
            fade = 32;
            shape->age = self->spawn.settings.spawnSetting4 << 4 & 0x100;
            break;
        case 1:
            fade = 32;
            if (self->subPhase != 0) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        default:
            if (self->step == 0) {
                shape->age = 0;
                self->step++;
            }
            shape->spinZ += 4;
            fade = (16 - shape->age) * 2;
            if (shape->age == 16) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    self->position.x = g_player.partPositions[0].x >> g_mapScaleShift;
    self->position.y = (g_player.partPositions[0].y >> g_mapScaleShift) - shape->driftX;
    self->position.z = g_player.partPositions[0].z >> g_mapScaleShift;
    if (self->spawn.settings.spawnSetting4 & 1) {
        shape->height += 24;
    } else {
        shape->height -= 24;
    }
    shape->halfWidth = TS(g_frameCounter << 5) >> 7;
    shape->spinY = TS(g_frameCounter << 5) >> 7;
    if ((self->flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    quad->corners->x = self->position.x << g_mapScaleShift;
    quad->corners->y = self->position.y << g_mapScaleShift;
    quad->corners->z = self->position.z << g_mapScaleShift;
    gte_ldv0(quad->corners);
    gte_rtps();
    gte_stflg(&g_projectionFlags);
    if (g_projectionFlags & GTE_OVERFLOW_FLAGS) {
        return;
    }
    gte_stsxy(&quad->screenCorners[0]);
    if (screenCornerYUnsigned(0) >= 240) {
        return;
    }
    if (screenCornerXUnsigned(0) >= 320) {
        return;
    }
    gte_stszotz(&quad->depth);
    if (quad->depth < 1) {
        return;
    }
    if (quad->depth > g_drawDistance) {
        return;
    }
    quad->cornerUvPairs[0] = 0x40c07fc0;
    quad->cornerUvPairs[1] = 0x40ff7fff;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    g_polygonTpage = 0x3e;
    g_polygonClut = 0x7c49;
    quad->corners->x = shape->halfWidth;
    quad->corners->y = shape->height;
    quad->corners->z = shape->spinY;
    RotMatrixZXY(quad->corners, (MATRIX *)matrix);
    quad->rotatedX = (TS(128) * shape->spinZ >> 12) - (TS(0) * shape->spinZ >> 12);
    quad->rotatedZ = (-TC(128) * shape->spinZ >> 12) - (-TC(0) * shape->spinZ >> 12);
    halfHeight = SquareRoot0(quad->rotatedX * quad->rotatedX + quad->rotatedZ * quad->rotatedZ);
    quad->colors[1].value = 0;
    quad->colors[0].value = 0;
    halfHeight >>= 1;
    quad->colors[0].channels.r = ((TC(g_frameCounter << 6) >> 6) + 80) * fade >> 5;
    quad->colors[0].channels.g = ((TS(g_frameCounter << 6) >> 6) + 80) * fade >> 5;
    quad->colors[1].channels.r = quad->colors[0].channels.r >> 1;
    quad->colors[1].channels.g = quad->colors[0].channels.g >> 1;
    for (i = 0; i < 32; i++) {
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        if (i == 0) {
            quad->corners->x = (quad->corners + 1)->x = TS(0) * shape->spinZ >> 12;
            quad->corners->z = (quad->corners + 1)->z = -TC(0) * shape->spinZ >> 12;
            (quad->corners + 2)->x = (quad->corners + 3)->x = TS(128) * shape->spinZ >> 12;
            (quad->corners + 2)->z = (quad->corners + 3)->z = -TC(128) * shape->spinZ >> 12;
            quad->corners->y = (quad->corners + 2)->y = -halfHeight;
            (quad->corners + 1)->y = (quad->corners + 3)->y = halfHeight;
            for (k = 0; k < 4; k++) {
                gte_ldv0(quad->corners + k);
                gte_rt();
                gte_stlvnl(&quad->rotatedX);
                (quad->corners + k)->x = quad->rotatedX + self->position.x << g_mapScaleShift;
                (quad->corners + k)->y = quad->rotatedY + self->position.y << g_mapScaleShift;
                (quad->corners + k)->z = quad->rotatedZ + self->position.z << g_mapScaleShift;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(quad->corners);
            gte_rtpt();
        } else {
            (quad->corners + 2)->x = (quad->corners + 3)->x = TS((i + 1) << 7) * shape->spinZ >> 12;
            (quad->corners + 2)->z = (quad->corners + 3)->z = -TC((i + 1) << 7) * shape->spinZ >> 12;
            (quad->corners + 2)->y = -halfHeight;
            (quad->corners + 3)->y = halfHeight;
            for (k = 2; k < 4; k++) {
                gte_ldv0(quad->corners + k);
                gte_rt();
                gte_stlvnl(&quad->rotatedX);
                (quad->corners + k)->x = quad->rotatedX + self->position.x << g_mapScaleShift;
                (quad->corners + k)->y = quad->rotatedY + self->position.y << g_mapScaleShift;
                (quad->corners + k)->z = quad->rotatedZ + self->position.z << g_mapScaleShift;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(quad->corners + 2);
            gte_rtps();
        }
        gte_nclip();
        gte_stopz(&g_polygonFirstHalfFacing);
        gte_ldv0(quad->corners + 3);
        gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
        gte_rtps();
        gte_nclip();
        gte_stopz(&g_polygonSecondHalfFacing);
        gte_stsxy(&quad->screenCorners[3]);
        if (screenCornerYUnsigned(0) < 240 || screenCornerYUnsigned(1) < 240 || screenCornerYUnsigned(2) < 240 ||
            screenCornerYUnsigned(3) < 240 ||
            (g_polygonAverageScreenY =
                 (screenCornerY(0) + screenCornerY(1) + screenCornerY(2) + screenCornerY(3)) >> 2) < 240) {
            gte_stsz4(&quad->cornerDepths[0], &quad->cornerDepths[1], &quad->cornerDepths[2], &quad->cornerDepths[3]);
            quad->depth = quad->cornerDepths[0] < quad->cornerDepths[1] ? quad->cornerDepths[1] : quad->cornerDepths[0];
            if (quad->depth < quad->cornerDepths[2]) {
                quad->depth = quad->cornerDepths[2];
            }
            if (quad->depth < quad->cornerDepths[3]) {
                quad->depth = quad->cornerDepths[3];
            }
            quad->depth >>= 2;
            if (quad->depth >= 1 && quad->depth <= g_drawDistance) {
                quad->colors[2].value = g_polygonFirstHalfFacing <= 0 && g_polygonSecondHalfFacing >= 0
                                            ? quad->colors[0].value
                                            : quad->colors[1].value;
                packet = g_nextPacket;
                setDrawTPage(packet, 1, 1, 0x3e);
                packet[0] = PACKET_TAG(packet + 2, 1);
                packet += 2;
                if ((i & 1) == 0) {
                    CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
                    CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
                    CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
                    CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
                    packet[1] = quad->colors[2].value | 0x2e000000;
                    packet[3] = g_corner0Uv | g_polygonClut << 16;
                    packet[5] = g_corner1Uv | g_polygonTpage << 16;
                    packet[7] = g_corner2Uv;
                    packet[9] = g_corner3Uv;
                    packet[0] = PACKET_TAG(packet + 10, 9);
                    packet += 10;
                }
                midpointX(0) = (screenCornerX(0) + screenCornerX(1)) >> 1;
                midpointY(0) = (screenCornerY(0) + screenCornerY(1)) >> 1;
                midpointX(1) = (screenCornerX(2) + screenCornerX(3)) >> 1;
                midpointY(1) = (screenCornerY(2) + screenCornerY(3)) >> 1;
                CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
                packet[4] = quad->midpoints[0];
                HOOK_CORNER_BETWEEN(packet, 1, &quad->screenCorners[0], 1, 2); /* frame interpolation */
                CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
                packet[8] = quad->midpoints[1];
                HOOK_CORNER_BETWEEN(packet, 3, &quad->screenCorners[2], 1, 2); /* frame interpolation */
                packet[1] = 0x3a000000;
                packet[3] = quad->colors[2].value;
                packet[5] = 0;
                packet[7] = quad->colors[2].value;
                packet[0] = PACKET_TAG(packet + 9, 8);
                packet += 9;
                packet[2] = quad->midpoints[0];
                HOOK_CORNER_BETWEEN(packet, 0, &quad->screenCorners[0], 1, 2); /* frame interpolation */
                CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
                packet[6] = quad->midpoints[1];
                HOOK_CORNER_BETWEEN(packet, 2, &quad->screenCorners[2], 1, 2); /* frame interpolation */
                CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
                packet[1] = quad->colors[2].value | 0x3a000000;
                packet[3] = 0;
                packet[5] = quad->colors[2].value;
                packet[7] = 0;
                packet[0] = g_orderingTable[quad->depth] | 0x08000000;
                g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
                packet += 9;
                g_nextPacket = packet;
            }
        }
    }
    shape->age++;
}

/* 0x800ECA78 */
void Stage52Unit_DrawGlowOnEntity(Unit *self)
{
    QuadDrawing *quad = &quadDrawing;
    ScatterUnitData *shape = SCATTER_UNIT_DATA(self);
    EntityBody *owner;
    uint32_t *packet;
    int radius;
    int height;
    int i;
    switch (self->state) {
        case 0:
            ZeroWordRange(shape, &self->data.words[3]);
            shape->age = 0;
            shape->halfWidth = (signed char)self->spawn.settings.spawnSetting2 << 2;
            shape->height = (signed char)self->spawn.settings.spawnSetting3 << 2;
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                ENTITY_START_STATE(self, 2);
            } else {
                self->spawn.settings.spawnSetting = g_player.index;
                ENTITY_START_STATE(self, 1);
            }
            break;
        case 1:
            if (shape->age == 16) {
                shape->age = 0;
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            break;
    }
    owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
    if ((owner->flags & ENTITY_ACTIVE) == 0) {
        RemoveUnit(self);
        return;
    }
    self->position.x = owner->position.components.x.parts.units;
    self->position.y = owner->position.components.y.parts.units;
    self->position.z = owner->position.components.z.parts.units;
    if ((self->flags & ENTITY_VISIBLE) == 0)
        return;
    quad->texture = 0x3e7c49;
    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        quad->cornerUvPairs[0] = 0x20bf2080;
        quad->cornerUvPairs[1] = 0x5fbf5f80;
        quad->colors[0].value = 0;
        quad->colors[0].channels.g = (TS(g_frameCounter << 6) >> 6) + 80;
        quad->colors[0].channels.b = (TC(g_frameCounter << 6) >> 6) + 80;
    } else {
        quad->cornerUvPairs[0] = 0x803f8000;
        quad->cornerUvPairs[1] = 0xbf3fbf00;
        quad->colors[0].value = 0;
        if (self->state == 2) {
            quad->colors[0].channels.g = (TC(g_frameCounter << 6) >> 6) + 80;
            quad->colors[0].channels.b = (TS(g_frameCounter << 6) >> 6) + 80;
        } else {
            quad->colors[0].channels.g = ((TC(g_frameCounter << 6) >> 6) + 80) * shape->age >> 4;
            quad->colors[0].channels.b = ((TS(g_frameCounter << 6) >> 6) + 80) * shape->age >> 4;
        }
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    quad->corners->y = (quad->corners + 1)->y = (quad->corners + 2)->y = (quad->corners + 3)->y = self->position.y
                                                                                                  << g_mapScaleShift;
    quad->corners->x = (quad->corners + 2)->x = self->position.x - shape->halfWidth << g_mapScaleShift;
    (quad->corners + 1)->x = (quad->corners + 3)->x = self->position.x + shape->halfWidth << g_mapScaleShift;
    quad->corners->z = (quad->corners + 1)->z = self->position.z - shape->halfWidth << g_mapScaleShift;
    (quad->corners + 2)->z = (quad->corners + 3)->z = self->position.z + shape->halfWidth << g_mapScaleShift;
    gte_ldv3c(quad->corners);
    gte_rtpt();
    gte_nclip();
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_ldv0(quad->corners + 3);
    gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
    gte_rtps();
    gte_nclip();
    gte_stopz(&g_polygonSecondHalfFacing);
    gte_stsxy(&quad->screenCorners[3]);
    if (screenCornerYUnsigned(0) < 240 || screenCornerYUnsigned(1) < 240 || screenCornerYUnsigned(2) < 240 ||
        screenCornerYUnsigned(3) < 240 ||
        (g_polygonAverageScreenY = (screenCornerY(0) + screenCornerY(1) + screenCornerY(2) + screenCornerY(3)) >> 2) <
            240) {
        gte_stsz4(&quad->cornerDepths[0], &quad->cornerDepths[1], &quad->cornerDepths[2], &quad->cornerDepths[3]);
        quad->depth = quad->cornerDepths[0] < quad->cornerDepths[1] ? quad->cornerDepths[1] : quad->cornerDepths[0];
        if (quad->depth < quad->cornerDepths[2]) {
            quad->depth = quad->cornerDepths[2];
        }
        if (quad->depth < quad->cornerDepths[3]) {
            quad->depth = quad->cornerDepths[3];
        }
        quad->depth >>= 2;
        if (quad->depth >= 1 && quad->depth <= g_drawDistance) {
            packet = g_nextPacket;
            CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
            CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
            CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
            packet[1] = quad->colors[0].value | 0x2e000000;
            packet[3] = g_corner0Uv | g_polygonClut << 16;
            packet[5] = g_corner1Uv | g_polygonTpage << 16;
            packet[7] = g_corner2Uv;
            packet[9] = g_corner3Uv;
            packet[0] = g_orderingTable[quad->depth] | 0x09000000;
            g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
            packet += 10;
            g_nextPacket = packet;
        }
    }
    radius = shape->halfWidth + 16;
    height = shape->height + (TS(g_frameCounter << 6) >> 9);
    for (i = 0; i < 32; i++) {
        if (i == 0) {
            quad->corners->x = (quad->corners + 1)->x = self->position.x + (TS(0) * radius >> 12) << g_mapScaleShift;
            quad->corners->z = (quad->corners + 1)->z = self->position.z + (-TC(0) * radius >> 12) << g_mapScaleShift;
            (quad->corners + 2)->x = (quad->corners + 3)->x = self->position.x + (TS(128) * radius >> 12)
                                                              << g_mapScaleShift;
            (quad->corners + 2)->z = (quad->corners + 3)->z = self->position.z + (-TC(128) * radius >> 12)
                                                              << g_mapScaleShift;
            quad->corners->y = (quad->corners + 2)->y = self->position.y - height << g_mapScaleShift;
            (quad->corners + 1)->y = (quad->corners + 3)->y = self->position.y + (height >> 1) << g_mapScaleShift;
            gte_ldv3c(quad->corners);
            gte_rtpt();
        } else {
            (quad->corners + 2)->x = (quad->corners + 3)->x = self->position.x + (TS((i + 1) << 7) * radius >> 12)
                                                              << g_mapScaleShift;
            (quad->corners + 2)->z = (quad->corners + 3)->z = self->position.z + (-TC((i + 1) << 7) * radius >> 12)
                                                              << g_mapScaleShift;
            (quad->corners + 2)->y = self->position.y - height << g_mapScaleShift;
            (quad->corners + 3)->y = self->position.y + (height >> 1) << g_mapScaleShift;
            gte_ldv0(quad->corners + 2);
            gte_rtps();
        }
        gte_nclip();
        gte_stopz(&g_polygonFirstHalfFacing);
        gte_ldv0(quad->corners + 3);
        gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
        gte_rtps();
        gte_nclip();
        gte_stopz(&g_polygonSecondHalfFacing);
        gte_stsxy(&quad->screenCorners[3]);
        if (screenCornerYUnsigned(0) < 240 || screenCornerYUnsigned(1) < 240 || screenCornerYUnsigned(2) < 240 ||
            screenCornerYUnsigned(3) < 240 ||
            (g_polygonAverageScreenY =
                 (screenCornerY(0) + screenCornerY(1) + screenCornerY(2) + screenCornerY(3)) >> 2) < 240) {
            gte_stsz4(&quad->cornerDepths[0], &quad->cornerDepths[1], &quad->cornerDepths[2], &quad->cornerDepths[3]);
            quad->depth = quad->cornerDepths[0] < quad->cornerDepths[1] ? quad->cornerDepths[1] : quad->cornerDepths[0];
            if (quad->depth < quad->cornerDepths[2]) {
                quad->depth = quad->cornerDepths[2];
            }
            if (quad->depth < quad->cornerDepths[3]) {
                quad->depth = quad->cornerDepths[3];
            }
            quad->depth >>= 2;
            if (quad->depth >= 1 && quad->depth <= g_drawDistance) {
                packet = g_nextPacket;
                setDrawTPage(packet, 1, 1, 0x3e);
                packet[0] = PACKET_TAG(packet + 2, 1);
                packet += 2;
                midpointX(0) = (screenCornerX(0) + screenCornerX(1)) >> 1;
                midpointY(0) = (screenCornerY(0) + screenCornerY(1)) >> 1;
                midpointX(1) = (screenCornerX(2) + screenCornerX(3)) >> 1;
                midpointY(1) = (screenCornerY(2) + screenCornerY(3)) >> 1;
                CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
                packet[4] = quad->midpoints[0];
                CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
                packet[8] = quad->midpoints[1];
                packet[1] = 0x3a000000;
                packet[3] = quad->colors[0].value;
                packet[5] = 0;
                packet[7] = quad->colors[0].value;
                HOOK_CORNER_BETWEEN(packet, 1, &quad->screenCorners[0], 1, 2); /* frame interpolation */
                HOOK_CORNER_BETWEEN(packet, 3, &quad->screenCorners[2], 1, 2); /* frame interpolation */
                packet[0] = PACKET_TAG(packet + 9, 8);
                packet += 9;
                packet[2] = quad->midpoints[0];
                CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
                packet[6] = quad->midpoints[1];
                CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
                packet[1] = quad->colors[0].value | 0x3a000000;
                packet[3] = 0;
                packet[5] = quad->colors[0].value;
                packet[7] = 0;
                HOOK_CORNER_BETWEEN(packet, 0, &quad->screenCorners[0], 1, 2); /* frame interpolation */
                HOOK_CORNER_BETWEEN(packet, 2, &quad->screenCorners[2], 1, 2); /* frame interpolation */
                packet[0] = g_orderingTable[quad->depth] | 0x08000000;
                g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
                packet += 9;
                g_nextPacket = packet;
            }
        }
    }
    shape->age++;
}

/* 0x800EDCB0 */
void Stage52Unit_DrawRisingSparks(Unit *self)
{
    short *point;
    short *points;
    int angleStep;
    EntityBody *owner;
    PartPosition *partPosition;
    int i;
    int k; /* First a model part number, later the heading of each spark. */
    uint32_t color;
    EffectSprite *packet;
    RisingSparkWork *spark;
    spark = g_risingSparkWork;
    points = SPARK_UNIT_DATA(self)->pointArray.coordinates;
    if (self->state == 0) {
        ZeroWordRange(&self->data, &self->data.words[3]);
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        point = points;
        i = 0;
        do {
            k = ((signed char)self->spawn.settings.spawnSetting2 + i) % 9;
            partPosition = &((ModelPartGroup *)GetModelPartGroup(owner, k >> 2))->positions[k & 3];
            point[0] = (partPosition->x >> g_mapScaleShift) - ((NEXT_RANDOM2() & 0x1f) - 16);
            point[1] = (partPosition->y >> g_mapScaleShift) - ((NEXT_RANDOM2() & 0x1f) - 16);
            point[2] = (partPosition->z >> g_mapScaleShift) - ((NEXT_RANDOM2() & 0x1f) - 16);
            point += 3;
            i++;
        } while (i < 2);
        for (; i < 4; i++) {
            point[0] = owner->position.components.x.parts.units - ((NEXT_RANDOM2() & 0x3f) - 32);
            point[1] = ((NEXT_RANDOM2() & 0x3f) - 96) + owner->position.components.y.parts.units;
            point[2] = owner->position.components.z.parts.units - ((NEXT_RANDOM2() & 0x3f) - 32);
            point += 3;
        }
        self->step = 24 - (NEXT_RANDOM2() & 7);
        self->phase = NEXT_RANDOM2();
        self->subPhase = NEXT_RANDOM2();
        self->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 1) + 3;
        self->spawn.settings.spawnSetting2 = 64 - (NEXT_RANDOM2() & 0x7f);
        self->spawn.settings.spawnSetting3 = -((NEXT_RANDOM2() & 0xf) + 32);
        self->spawn.settings.spawnSetting4 = 64 - (NEXT_RANDOM2() & 0x7f);
    }
    if (self->state < (self->step >> 1)) {
        color = self->state * 192U / (self->step >> 1);
    } else {
        color = (self->step - self->state) * 192U / (self->step >> 1);
    }
    color |= (color << 8) | ((color << 15) & 0xff0000);
    packet = (EffectSprite *)g_nextEffectPacket;
    point = points;
    i = 0;
    do {
        spark->point.x = point[0] << g_mapScaleShift;
        spark->point.y = point[1] << g_mapScaleShift;
        spark->point.z = point[2] << g_mapScaleShift;
        spark->point.pad = 0;
        packet->colorCode = color | 0x2e000000;
        packet->xy = *(uint32_t *)&spark->point.x;
        packet->z = *(uint32_t *)&spark->point.z;
        packet->uv0Clut = 0x7c502020;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->sizeAngle = (signed char)self->spawn.settings.spawnSetting;
        packet->x3y3 = 0;
        packet++;
        point += 3;
        i++;
    } while (i < 4);
    g_nextEffectPacket = (uint32_t *)packet;
    if (++self->state == self->step) {
        RemoveUnit(self);
        return;
    }
    k = self->phase << 4;
    angleStep = self->subPhase << 4;
    spark->movement.x = (signed char)self->spawn.settings.spawnSetting2;
    spark->movement.y = (signed char)self->spawn.settings.spawnSetting3;
    spark->movement.z = (signed char)self->spawn.settings.spawnSetting4;
    point = points;
    i = 0;
    do {
        spark->point.x = point[0];
        spark->point.y = point[1];
        spark->point.z = point[2];
        MoveShortPositionAtHeading(&spark->point.x, k, spark->movement.x, spark->movement.y, spark->movement.z);
        point[0] = spark->point.x;
        point[1] = spark->point.y;
        point[2] = spark->point.z;
        k += angleStep;
        point += 3;
        i++;
    } while (i < 4);
    self->phase += 4;
    self->subPhase += 2;
}

extern UnitFunc g_stage52UnitVariants[];

/* 0x800EBDD0 */
void UpdateStage52Unit(Unit *self)
{
    ENTITY_HANDLER(self, g_stage52UnitVariants, variant)(self);
}

/* 0x800EF504 */
void Stage52Unit_DrawPulsingGlowDisk(Unit *self)
{
    uint32_t color;
    int radiusX;
    int radiusY;
    uint32_t *ot;
    EllipsePoint center;
    EllipsePoint previousPoint;
    EllipsePoint point;
    int brightness;
    uint32_t *packet;
    int i;
    ScatterUnitData *data;

    data = SCATTER_UNIT_DATA(self);
    switch (self->state) {
        case 0:
            if (self->step == 0) {
                data->age = 0;
                self->step++;
            }
            brightness = data->age * 2;
            if (data->age == 32) {
                ENTITY_START_STATE(self, 1);
            }
            break;
        case 1:
            if (self->step == 0) {
                data->age = 0;
                self->step++;
            }
            brightness = 64;
            if (self->subPhase != 0) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (self->step == 0) {
                data->age = 0;
                self->step++;
            }
            brightness = ((rcossin_tbl + 1)[((data->age << 7) & ANGLE_MASK) * 2] >> 9) + 56;
            if (self->subPhase != 0 && (data->age & 0x1f) == 31) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (self->step == 0) {
                data->age = 0;
                self->step++;
            }
            brightness = data->age * 4 + 64;
            if (data->age == 16) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        default:
            if (self->step == 0) {
                data->age = 0;
                self->step++;
            }
            brightness = (32 - data->age) * 4;
            self->position.y--;
            if (data->age == 32) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    if (brightness == 64) {
        color = 0x306060;
    } else {
        color = (brightness * 96) >> 6;
        color |= (color << 8) | ((color << 15) & 0xff0000);
    }
    TransformPlayerRenderVector(&self->position.x, &center.x);
    radiusY = ProjectRenderVector(&self->position.x, (signed char)self->spawn.settings.spawnSetting * 4, 0);
    radiusX = ProjectRenderVector(&self->position.x, (signed char)self->spawn.settings.spawnSetting2 * 4, 0);
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, 0x3e);
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + 2, 1);
    packet += 2;
    previousPoint.x = center.x;
    previousPoint.y = radiusY + center.y;
    for (i = 0; i < 64; i++) {
        point.x = g_sinTable64[(i + 1) & 0x3f] * radiusX / 4096 + center.x;
        point.y = g_cosTable64[(i + 1) & 0x3f] * radiusY / 4096 + center.y;
        memcpy(&((POLY_G3 *)packet)->x0, &previousPoint, sizeof(previousPoint));
        memcpy(&((POLY_G3 *)packet)->x1, &center, sizeof(center));
        memcpy(&((POLY_G3 *)packet)->x2, &point, sizeof(point));
        HookCornersMadeFrom(packet, 7, &center); /* frame interpolation */
        PRIM_RGBC((POLY_G3 *)packet) = 0x32000000;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = color;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0;
        ((POLY_G3 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), 6);
        packet += GPU_PACKET_WORDS(POLY_G3);
        previousPoint = point;
    }
    packet -= GPU_PACKET_WORDS(POLY_G3);
    *packet = PACKET_TAG(PACKET_AT(*ot), 6);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(POLY_G3);
    g_nextPacket = packet;
    data->age++;
}

/* 0x800ED688 */
void Stage52Unit_DrawRingColumn(Unit *self)
{
    QuadDrawing *quad = &quadDrawing;
    int dx;
    int dz;
    int ringHeight;
    int length;
    int firstHeight;
    int i;
    int j;
    int angle;
    uint32_t *packet;

    dx = (TS(128) * 5 >> 5) - (TS(0) * 5 >> 5);
    dz = (-TC(128) * 5 >> 5) - (-TC(0) * 5 >> 5);
    quad->rotatedX = dx;
    quad->rotatedZ = dz;
    length = SquareRoot0(dx * dx + dz * dz);
    quad->texture = 0x3e7c49;
    quad->cornerUvPairs[0] = 0x3fff00ff;
    quad->cornerUvPairs[1] = 0x3fc000c0;
    quad->colors[0].value = quad->colors[1].value = 0x201020;
    ringHeight = length << g_mapScaleShift;
    firstHeight = ringHeight * -16 - (128 << g_mapScaleShift);
    BeginFIRingColumn(self, ringHeight, firstHeight); /* frame interpolation */
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    i = 0;
    do {
        quad->corners->y = (quad->corners + 2)->y = ringHeight * i + firstHeight;
        (quad->corners + 1)->y = (quad->corners + 3)->y = quad->corners->y + ringHeight;
        if (i & 1) {
            angle = g_frameCounter;
        } else {
            angle = -g_frameCounter;
        }
        j = 0;
        do {
            if (j == 0) {
                quad->corners->x = (quad->corners + 1)->x = (TS(angle) * 5 >> 5) << g_mapScaleShift;
                quad->corners->z = (quad->corners + 1)->z = (-TC(angle) * 5 >> 5) << g_mapScaleShift;
                (quad->corners + 2)->x = (quad->corners + 3)->x = (TS(angle + 128) * 5 >> 5) << g_mapScaleShift;
                (quad->corners + 2)->z = (quad->corners + 3)->z = (-TC(angle + 128) * 5 >> 5) << g_mapScaleShift;
                gte_ldv3c(quad->corners);
                gte_rtpt();
            } else {
                (quad->corners + 2)->x = (quad->corners + 3)->x = (TS((j + 1) * 128 + angle) * 5 >> 5)
                                                                  << g_mapScaleShift;
                (quad->corners + 2)->z = (quad->corners + 3)->z = (-TC((j + 1) * 128 + angle) * 5 >> 5)
                                                                  << g_mapScaleShift;
                gte_ldv0(quad->corners + 2);
                gte_rtps();
            }
            gte_nclip();
            gte_stopz(&g_polygonFirstHalfFacing);
            gte_ldv0(quad->corners + 3);
            gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
            gte_rtps();
            gte_nclip();
            gte_stopz(&g_polygonSecondHalfFacing);
            if (g_polygonFirstHalfFacing >= 0 || g_polygonSecondHalfFacing <= 0) {
                gte_stsxy(&quad->screenCorners[3]);
                if (screenCornerYUnsigned(0) < 240 || screenCornerYUnsigned(1) < 240 ||
                    screenCornerYUnsigned(2) < 240 || screenCornerYUnsigned(3) < 240 ||
                    (g_polygonAverageScreenY =
                         (screenCornerY(0) + screenCornerY(1) + screenCornerY(2) + screenCornerY(3)) >> 2) < 240) {
                    gte_stsz4(&quad->cornerDepths[0], &quad->cornerDepths[1], &quad->cornerDepths[2],
                              &quad->cornerDepths[3]);
                    quad->depth =
                        quad->cornerDepths[0] < quad->cornerDepths[1] ? quad->cornerDepths[1] : quad->cornerDepths[0];
                    if (quad->depth < quad->cornerDepths[2]) {
                        quad->depth = quad->cornerDepths[2];
                    }
                    if (quad->depth < quad->cornerDepths[3]) {
                        quad->depth = quad->cornerDepths[3];
                    }
                    quad->depth >>= 2;
                    if (quad->depth >= 1 && quad->depth <= g_drawDistance) {
                        packet = g_nextPacket;
                        CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
                        CopyScreenPoint(&packet[5], &quad->screenCorners[1]); /* frame interpolation */
                        CopyScreenPoint(&packet[8], &quad->screenCorners[2]); /* frame interpolation */
                        CopyScreenPoint(&packet[11], &quad->screenCorners[3]); /* frame interpolation */
                        packet[1] = quad->colors[0].value | 0x3e000000;
                        packet[4] = quad->colors[1].value;
                        packet[7] = quad->colors[0].value;
                        packet[10] = quad->colors[1].value;
                        packet[3] = g_corner0Uv | g_polygonClut << 16;
                        packet[6] = g_corner1Uv | g_polygonTpage << 16;
                        packet[9] = g_corner2Uv;
                        packet[12] = g_corner3Uv;
                        packet[0] = g_orderingTable[quad->depth] | 0x0c000000;
                        g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
                        g_nextPacket = packet + 13;
                    }
                }
            }
            j++;
        } while (j < 32);
        i++;
    } while (i < 32);
    EndFIRingColumn(); /* frame interpolation */
}

/* 0x800EEB34 */
void Stage52Unit_DrawSpinningQuad(Unit *self)
{
    int matrix[8];
    ScatterUnitData *motion = SCATTER_UNIT_DATA(self);
    int fade;
    int radius;
    uint32_t color;
    short halfHeight;
    uint32_t *packet;
    QuadDrawing *quad = &quadDrawing;

    switch (self->state) {
        case 0:
            if (self->step == 0) {
                ZeroWordRange(motion, &self->data.words[3]);
                motion->age = 0;
                motion->halfWidth = (signed char)self->spawn.settings.spawnSetting2;
                motion->height = NEXT_RANDOM2() & 0xfff;
                motion->spinY = NEXT_RANDOM2() & 0xfff;
                motion->spinZ = NEXT_RANDOM2() & 0xfff;
                motion->driftX = motion->height - ((NEXT_RANDOM2() & 0xff) - 128);
                motion->driftY = motion->spinY - ((NEXT_RANDOM2() & 0xff) - 128);
                motion->driftZ = motion->spinZ - ((NEXT_RANDOM2() & 0xff) - 128);
                self->spawn.settings.spawnSetting2 = 2 - (NEXT_RANDOM2() & 3);
                self->spawn.settings.spawnSetting3 = 2 - (NEXT_RANDOM2() & 3);
                self->spawn.settings.spawnSetting4 = 2 - (NEXT_RANDOM2() & 3);
                self->step++;
            }
            fade = motion->age * 2;
            if (motion->age == 32) {
                ENTITY_SET_STATE(self, 1);
            }
            break;
        case 1:
            if (self->step == 0) {
                motion->age = 0;
                self->step++;
            }
            fade = -1;
            if (motion->age == motion->halfWidth) {
                ENTITY_SET_STATE(self, 2);
            }
            break;
        default:
            if (self->step == 0) {
                motion->age = 0;
                self->step++;
            }
            fade = (32 - motion->age) * 2;
            if (motion->age == 32) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        Unit *owner = GetEntityByHandle(self->spawn.settings.spawnSetting);
        self->position.x = owner->position.x;
        self->position.y = owner->position.y;
        self->position.z = owner->position.z;
    }
    if (fade != -1) {
        radius = self->extra.size * fade >> 6;
        color = (fade * 128) >> 6;
        color |= color << 8 | (color << 15 & 0xff0000);
    } else {
        radius = self->extra.size;
        color = 0x408080;
    }
    quad->corners[0].x = self->position.x << g_mapScaleShift;
    quad->corners[0].y = self->position.y << g_mapScaleShift;
    quad->corners[0].z = self->position.z << g_mapScaleShift;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    /* corners[3] holds the spin angles here. */
    quad->corners[3].x = motion->height;
    quad->corners[3].y = motion->spinY;
    quad->corners[3].z = motion->spinZ;
    RotMatrixZXY(&quad->corners[3], (MATRIX *)matrix);
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    halfHeight = radius >> 2;
    quad->corners[1].x = TS(motion->age * 128) * radius >> 12;
    quad->corners[1].y = halfHeight;
    quad->corners[1].z = -TC(motion->age * 128) * radius >> 12;
    gte_ldv0(&quad->corners[1]);
    gte_rt();
    gte_stlvnl(&quad->rotatedX);
    quad->corners[1].x = (quad->rotatedX + self->position.x) << g_mapScaleShift;
    quad->corners[1].y = (quad->rotatedY + self->position.y) << g_mapScaleShift;
    quad->corners[1].z = (quad->rotatedZ + self->position.z) << g_mapScaleShift;
    quad->corners[3].x = motion->driftX;
    quad->corners[3].y = motion->driftY;
    quad->corners[3].z = motion->driftZ;
    RotMatrixZXY(&quad->corners[3], (MATRIX *)matrix);
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    quad->corners[2].x = TS(motion->age * 128) * radius >> 12;
    quad->corners[2].y = -halfHeight;
    quad->corners[2].z = -TC(motion->age * 128) * radius >> 12;
    gte_ldv0(&quad->corners[2]);
    gte_rt();
    gte_stlvnl(&quad->rotatedX);
    quad->corners[2].x = (quad->rotatedX + self->position.x) << g_mapScaleShift;
    quad->corners[2].y = (quad->rotatedY + self->position.y) << g_mapScaleShift;
    quad->corners[2].z = (quad->rotatedZ + self->position.z) << g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv3c(&quad->corners[0]);
    gte_rtpt();
    gte_nclip();
    gte_stopz(&g_polygonFirstHalfFacing);
    gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
    if (screenCornerYUnsigned(0) < 240 || screenCornerYUnsigned(1) < 240 || screenCornerYUnsigned(2) < 240 ||
        (g_polygonAverageScreenY = (screenCornerY(0) + screenCornerY(1) + screenCornerY(2)) / 3) < 240) {
        gte_stsz3(&quad->cornerDepths[0], &quad->cornerDepths[1], &quad->cornerDepths[2]);
        quad->depth = quad->cornerDepths[0] < quad->cornerDepths[1] ? quad->cornerDepths[1] : quad->cornerDepths[0];
        if (quad->depth < quad->cornerDepths[2]) {
            quad->depth = quad->cornerDepths[2];
        }
        quad->depth >>= 2;
        if (quad->depth >= 1 && quad->depth <= g_drawDistance) {
            screenCornerX(3) = (screenCornerX(1) + screenCornerX(2)) >> 1;
            screenCornerY(3) = (screenCornerY(1) + screenCornerY(2)) >> 1;
            packet = g_nextPacket;
            setDrawTPage(packet, 1, 1, 0x3e);
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet += 2;
            CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
            packet[6] = quad->screenCorners[3];
            packet[1] = color | 0x32000000;
            packet[3] = 0;
            packet[5] = 0;
            HOOK_CORNER_BETWEEN(packet, 2, &quad->screenCorners[1], 1, 2); /* frame interpolation */
            packet[0] = PACKET_TAG(packet + 7, 6);
            packet += 7;
            CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
            packet[4] = quad->screenCorners[3];
            CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
            packet[1] = color | 0x32000000;
            packet[3] = 0;
            packet[5] = 0;
            HOOK_CORNER_BETWEEN(packet, 1, &quad->screenCorners[1], 1, 2); /* frame interpolation */
            packet[0] = g_orderingTable[quad->depth] | 0x06000000;
            packet += 7;
            g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
            g_nextPacket = packet;
        }
    }
    motion->age++;
    motion->height += (signed char)self->spawn.settings.spawnSetting2;
    motion->spinY += (signed char)self->spawn.settings.spawnSetting3;
    motion->spinZ += (signed char)self->spawn.settings.spawnSetting4;
    motion->driftX += (signed char)self->spawn.settings.spawnSetting2;
    motion->driftY += (signed char)self->spawn.settings.spawnSetting3;
    motion->driftZ += (signed char)self->spawn.settings.spawnSetting4;
}

/* 0x800EE2A0 */
void Stage52Unit_DrawTrailingRibbon(Unit *self)
{
    int fade;
    int i;
    int red, green, blue;
    EffectSprite *packet;
    uint32_t uv;
    TrailingRibbonWork *work = &g_trailingRibbonWork;
    Unit *unit;
    TrailingRibbonUnitData *data = TRAILING_RIBBON_UNIT_DATA(self);
    switch (self->state) {
        case 0:
            switch (self->step) {
                case 0:
                    ZeroWordRange(data, &self->data.words[3]);
                    self->phase = 0;
                    for (i = 0; i < 8; i++) {
                        data->heights[i] = self->position.y;
                    }
                    self->step++;
                    break;
            }
            fade = self->phase;
            if (self->phase == 63) {
                ENTITY_SET_STATE(self, 1);
            }
            break;
        case 1:
            if (self->step == 0) {
                self->step++;
                self->phase = 0;
            }
            fade = -1;
            if (self->subPhase == 1) {
                ENTITY_SET_STATE(self, 2);
            }
            break;
        default:
            if (self->step == 0) {
                self->step++;
                self->phase = 0;
            }
            fade = (32 - self->phase) * 2;
            if (self->phase == 32) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    for (i = 7; i > 0; i--) {
        data->heights[i] = data->heights[i - 1];
    }
    data->heights[0] = (rcossin_tbl[((self->spawn.spawnSettings << 4) & 0xfff) * 2] >> 10) + self->position.y;
    if ((self->spawn.spawnSettings & 3) == 0 && (signed char)self->spawn.settings.spawnSetting4 > 0) {
        self->position.y++;
        self->spawn.settings.spawnSetting4--;
    }
    work->colors[0].channels.r = (rcossin_tbl[((self->spawn.spawnSettings << 4) & 0xfff) * 2] >> 7) + 80;
    work->colors[0].channels.g = ((rcossin_tbl + 1)[((self->spawn.spawnSettings << 5) & 0xfff) * 2] >> 7) + 80;
    work->colors[0].channels.b = 80 - (rcossin_tbl[((self->spawn.spawnSettings << 6) & 0xfff) * 2] >> 7);
    work->colors[0].channels.code = 0;
    if (fade != -1) {
        red = work->colors[0].channels.r;
        green = work->colors[0].channels.g;
        work->colors[0].channels.r = red * fade >> 6;
        blue = work->colors[0].channels.b;
        work->colors[0].channels.g = green * fade >> 6;
        work->colors[0].channels.b = blue * fade >> 6;
    }
    for (i = 1; i < 8; i++) {
        int gradient = 64 - (i << 3);
        (work->colors + i)->channels.r = work->colors[0].channels.r * gradient >> 6;
        (work->colors + i)->channels.g = work->colors[0].channels.g * gradient >> 6;
        (work->colors + i)->channels.b = work->colors[0].channels.b * gradient >> 6;
        (work->colors + i)->channels.code = 0;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    work->point.pad = 0;
    i = 0;
    do {
        work->point.x = self->position.x << g_mapScaleShift;
        work->point.y = data->heights[i] << g_mapScaleShift;
        work->point.z = self->position.z << g_mapScaleShift;
        uv = (((i + 1) << 8) >> 6) | ((((i + self->spawn.spawnSettings) << 8) & 0xfff) << 16);
        packet->colorCode = (work->colors + i)->value | 0x2e000000;
        packet->xy = *(uint32_t *)&work->point;
        packet->z = *(uint32_t *)&work->point.z;
        packet->sizeAngle = uv;
        packet->uv0Clut = 0x7d502020;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->x3y3 = 0;
        packet++;
        i++;
    } while (i < 8);
    g_nextEffectPacket = (uint32_t *)packet;
    if (self->state == 1) {
        if ((NEXT_RANDOM2() & 7) == 0) {
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 3;
                unit->type = 0x21;
                unit->variant = 5;
                unit->spawnFlags |= 2;
                unit->position.x = self->position.x;
                unit->position.y = data->heights[0];
                unit->position.z = self->position.z;
                unit->spawn.spawnSettings = work->colors[0].value;
            }
        }
    }
    self->spawn.spawnSettings++;
    self->phase++;
}

/* 0x800EE750 */
void Stage52Unit_DrawDriftingSprite(Unit *self)
{
    ScatterUnitData *data = SCATTER_UNIT_DATA(self);
    EffectSprite *packet;
    int product;
    TrailingRibbonWork *work = &g_trailingRibbonWork;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->age = 0;
        data->halfWidth = 40 - (NEXT_RANDOM2() & 0xf);
        data->driftY = NEXT_RANDOM2() & 0xfff;
        data->driftZ = (NEXT_RANDOM2() & 7) + 8;
        data->driftX = (NEXT_RANDOM2() & 1) + 2;
        data->height = 32 - (NEXT_RANDOM2() & 0x3f);
        data->spinY = -((NEXT_RANDOM2() & 0xf) + 16);
        data->spinZ = 32 - (NEXT_RANDOM2() & 0x3f);
    }
    work->colors[0].value = 0;
    if (data->age < (data->halfWidth >> 1)) {
        product = (signed char)self->spawn.settings.spawnSetting * data->age;
        work->colors[0].channels.r = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting2 * data->age;
        work->colors[0].channels.g = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting3 * data->age;
        work->colors[0].channels.b = product / (uint32_t)(data->halfWidth >> 1);
    } else {
        product = (signed char)self->spawn.settings.spawnSetting * (data->halfWidth - data->age);
        work->colors[0].channels.r = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting2 * (data->halfWidth - data->age);
        work->colors[0].channels.g = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting3 * (data->halfWidth - data->age);
        work->colors[0].channels.b = product / (uint32_t)(data->halfWidth >> 1);
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    work->point.x = self->position.x << g_mapScaleShift;
    work->point.y = self->position.y << g_mapScaleShift;
    work->point.z = self->position.z << g_mapScaleShift;
    work->point.pad = 0;
    packet->colorCode = work->colors[0].value | 0x2e000000;
    packet->z = *(uint32_t *)&work->point.z;
    packet->xy = *(uint32_t *)&work->point.x;
    packet->uv0Clut = 0x7c502020;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = data->driftX;
    packet->x3y3 = 0;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
    if (++data->age == data->halfWidth) {
        RemoveUnit(self);
        return;
    }
    MoveShortPositionAtHeading(&self->position.x, data->driftY, data->height, data->spinY, data->spinZ);
    data->driftY += data->driftZ;
}
