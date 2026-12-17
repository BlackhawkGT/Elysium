#include "frame_counter.h"
#include "ps1_libgte.h"

#include "ps1_libc.h"
#include "angles.h"
#include "draw_env.h"
#include "effect_ellipse.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "units.h"
#include <INLINE_C.H>
#include "camera_orbit.h"
#include "position_math_functions.h"
#include "quad_drawing.h"
#include "random.h"
#include "stage_sparks.h"

#define TS(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2)
#define TC(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2 + 1)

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
