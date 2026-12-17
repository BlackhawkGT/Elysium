#include "frame_counter.h"
#include "ps1_libgte.h"
#include "libgpu.h"
#include "stage_sparks.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "effect_sprite.h"
#include "random.h"
#include "model_part_group.h"
#include <INLINE_C.H>
#include "angles.h"
#include "camera_orbit.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "quad_drawing.h"
#include "units.h"
#include "entity_variant_dispatch.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "entity_model_parts.h"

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
