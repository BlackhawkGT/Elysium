/* Stage unit 0x02 belongs to Mother Zone F. */

#include "frame_counter.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "sera_black_hole.h"
#include "struct_copies.h"
#include <INLINE_C.H>
#include "game_globals.h"
#include "model_matrix_work.h"
#include "packet_tags.h"
#include "sky_effects.h"
#include "screen_fade_tasks.h"
#include "draw_env.h"
#include "libgpu.h"
#include "angles.h"
#include "random.h"
#include "stage_sparks.h"
#include "entity_variant_dispatch.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800F35EC */
void SeraBlackHole_SpawnPeriodically(Unit *self)
{
    Unit *unit;
    SeraBlackHoleWork *work = SERA_BLACK_HOLE_WORK(self);

    if (self->subPhase == 0) {
        self->state = 2;
        return;
    }
    if (work->spawnCount == 0) {
        self->state = 2;
        return;
    }
    if ((int)g_frameCounter % (int)work->spawnInterval == 0) {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->spawnFlags = self->spawnFlags;
            unit->type = 2;
            *(ResidualVector *)&unit->position = *(ResidualVector *)&self->position;
            unit->subPhase = self->subPhase;
            unit->spawn.spawnSettings = self->spawn.spawnSettings;
            SERA_BLACK_HOLE_DATA(unit)->owner = self;
            if (self->variant != 0) {
                unit->step = self->variant;
            } else {
                if (SERA_BLACK_HOLE_DATA(self)->nextRing != 0) {
                    unit->step = 1;
                } else {
                    unit->step = 2;
                }
                SERA_BLACK_HOLE_DATA(self)->nextRing = SERA_BLACK_HOLE_DATA(self)->nextRing == 0;
            }
            if (work->spawnCount != 255) {
                work->spawnCount--;
            }
        }
    }
}

/* 0x800F3740 */
void DrawSeraBlackHole(Unit *hole)
{
    LongVector center;
    PaddedShortVector column[3];
    PaddedShortVector screenCenter;
    ScreenPoint points[4];
    int16_t u[4];
    int16_t v[4];
    SeraBlackHoleWork *work;
    Unit *owner;
    MatrixCopy *matrix;
    uint32_t *ot;
    uint32_t *packet;
    int16_t base;
    int16_t y;
    int16_t height;
    int16_t bottom;
    unsigned int ring;
    int innerDrawRadius, innerSampleRadius, outerDrawRadius, outerSampleRadius;
    int sinValue, cosValue;
    uint32_t innerPoint, outerPoint;
    int pageOffset;
    int angle;
    uint16_t tpage;

    work = SERA_BLACK_HOLE_WORK(hole);
    owner = SERA_BLACK_HOLE_DATA(hole)->owner;
    if (owner != 0) {
        if ((signed char)owner->flags != 0) {
            hole->subPhase = owner->subPhase;
        } else {
            SERA_BLACK_HOLE_DATA(hole)->owner = 0;
        }
    }
    if (hole->subPhase == 0) {
        hole->state = 2;
        return;
    }
    bottom = hole->subPhase << 4;
    base = SERA_BLACK_HOLE_DATA(hole)->ringOffset;
    height = work->ringHeight << 4;
    y = base;
    if (y < -height || y > bottom) {
        hole->state = 2;
        return;
    }
    if (bottom - y < height) {
        height = bottom - base;
    }
    if (y < 0) {
        height += base;
        base = 0;
    }
    SERA_BLACK_HOLE_DATA(hole)->ringOffset = y + work->verticalSpeed;
    matrix = &g_identityMatrix;
    matrix->v[0] = 4096;
    matrix->v[1] = 0;
    matrix->v[2] = 4096;
    matrix->v[3] = 0;
    matrix->v[4] = 4096;
    matrix->v[5] = 0;
    matrix->v[6] = 0;
    matrix->v[7] = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&hole->position);
    gte_rt();
    gte_stlvnl(&center);
    if (center.z > g_drawDistance * 4) {
        return;
    }
    if (center.z < 192) {
        return;
    }
    gte_rtps_b();
    gte_stsxy(&screenCenter);
    if (!IN_WIDE_RANGE(screenCenter.x, 352, 1024)) { /* widescreen */
        return;
    }
    if ((uint16_t)(screenCenter.y + 136) > 1024) {
        return;
    }
    BeginFIBlackHole(hole, base, height, hole->step & 1, g_drawBufferTpages[g_drawBufferIndex]); /* frame interpolation */
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    ot = &g_currentDrawBuffer->orderingTable[3];
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    column[0].x = column[1].x = column[2].x = center.x;
    column[0].z = column[1].z = column[2].z = center.z;
    column[0].y = center.y - base;
    column[1].y = center.y - (base + height);
    column[2].y = center.y;
    gte_ldv3c(column);
    ring = 10;
    packet = g_nextPacket;
    gte_rtpt_b();
    gte_stsxy3c(points);
    base = points[2].y - points[0].y;
    height = (points[2].y - points[1].y) - base;
    if (hole->step & 1) {
        outerSampleRadius = (g_seraBlackHoleRing[1] * height >> 12) + base;
        outerDrawRadius = (g_seraBlackHoleRing[0] * height >> 10) + base;
    } else {
        outerDrawRadius = (g_seraBlackHoleRing[21] * height >> 12) + base;
        outerSampleRadius = (g_seraBlackHoleRing[20] * height >> 10) + base;
    }
    while (ring-- > 0) {
        innerDrawRadius = outerDrawRadius;
        innerSampleRadius = outerSampleRadius;
        if (hole->step & 1) {
            outerSampleRadius = (g_seraBlackHoleRing[(10 - ring) * 2 + 1] * height >> 12) + base;
            outerDrawRadius = (g_seraBlackHoleRing[(10 - ring) * 2] * height >> 10) + base;
        } else {
            outerDrawRadius = (g_seraBlackHoleRing[ring * 2 + 1] * height >> 12) + base;
            outerSampleRadius = (g_seraBlackHoleRing[ring * 2] * height >> 10) + base;
        }
        if (outerDrawRadius == innerDrawRadius) {
            continue;
        }
        sinValue = g_sinTable64[0];
        cosValue = g_cosTable64[0];
        innerPoint = ((innerDrawRadius * sinValue >> 12) + screenCenter.y) << 16 |
                     (uint16_t)(screenCenter.x + (innerDrawRadius * cosValue >> 12));
        outerPoint = ((outerDrawRadius * sinValue >> 12) + screenCenter.y) << 16 |
                     (uint16_t)(screenCenter.x + (outerDrawRadius * cosValue >> 12));
        pageOffset = (*(int16_t *)&packet[2] >= 160) << 6;
        u[2] = screenCenter.x + (cosValue * innerSampleRadius >> 12) - pageOffset;
        v[2] = screenCenter.y + (sinValue * innerSampleRadius >> 12);
        u[3] = screenCenter.x + (cosValue * outerSampleRadius >> 12) - pageOffset;
        v[3] = screenCenter.y + (sinValue * outerSampleRadius >> 12);
        angle = 64;
        do {
            angle -= 4;
            *(int32_t *)&u[0] = (u[3] + pageOffset) << 16 | BLACK_HOLE_PLACE(u[2] + pageOffset); /* widescreen */
            *(int32_t *)&v[0] = *(int32_t *)&v[2];
            packet[2] = innerPoint;
            packet[6] = outerPoint;
            sinValue = g_sinTable64[angle];
            cosValue = g_cosTable64[angle];
            innerPoint = ((innerDrawRadius * sinValue >> 12) + screenCenter.y) << 16 |
                         (uint16_t)(screenCenter.x + (innerDrawRadius * cosValue >> 12));
            outerPoint = ((outerDrawRadius * sinValue >> 12) + screenCenter.y) << 16 |
                         (uint16_t)(screenCenter.x + (outerDrawRadius * cosValue >> 12));
            packet[4] = innerPoint;
            packet[8] = outerPoint;
            /* The texture is the frame buffer; right of the screen center it reads the page 64 pixels further on. */
            if (*(int16_t *)&packet[2] < 160) {
                pageOffset = 0;
                tpage = getTPage(2, 0, 0, g_drawBufferTpages[g_drawBufferIndex]);
            } else {
                pageOffset = 64;
                tpage = getTPage(2, 0, 64, g_drawBufferTpages[g_drawBufferIndex]);
                u[0] -= 64;
                u[1] -= 64;
            }
            u[2] = screenCenter.x + (cosValue * innerSampleRadius >> 12) - pageOffset;
            v[2] = screenCenter.y + (sinValue * innerSampleRadius >> 12);
            u[3] = screenCenter.x + (cosValue * outerSampleRadius >> 12) - pageOffset;
            v[3] = screenCenter.y + (sinValue * outerSampleRadius >> 12);
            BLACK_HOLE_PLACES_TO_BYTES(u); /* widescreen */
            if (u[0] >= 0x100) {
                u[0] = 0xff;
            }
            if (u[1] >= 0x100) {
                u[1] = 0xff;
            }
            if (u[2] >= 0x100) {
                u[2] = 0xff;
            }
            if (u[3] >= 0x100) {
                u[3] = 0xff;
            }
            if (g_screenExtraWidth == 0 && (int16_t)(u[0] & u[1] & u[2] & u[3]) == 0xff) { /* widescreen */
                continue;
            }
            if (v[0] >= 0xf0) {
                v[0] = 0xef;
            }
            if (v[1] >= 0xf0) {
                v[1] = 0xef;
            }
            if (v[2] >= 0xf0) {
                v[2] = 0xef;
            }
            if (v[3] >= 0xf0) {
                v[3] = 0xef;
            }
            if ((int16_t)(v[0] & v[1] & v[2] & v[3]) == 0xef) {
                continue;
            }
            if (u[0] < 0) {
                u[0] = 0;
            }
            if (u[1] < 0) {
                u[1] = 0;
            }
            if (u[2] < 0) {
                u[2] = 0;
            }
            if (u[3] < 0) {
                u[3] = 0;
            }
            if (g_screenExtraWidth == 0 && (int16_t)(u[0] | u[1] | u[2] | u[3]) == 0) { /* widescreen */
                continue;
            }
            if (v[0] < 0) {
                v[0] = 0;
            }
            if (v[1] < 0) {
                v[1] = 0;
            }
            if (v[2] < 0) {
                v[2] = 0;
            }
            if (v[3] < 0) {
                v[3] = 0;
            }
            if ((int16_t)(v[0] | v[1] | v[2] | v[3]) == 0) {
                continue;
            }
            packet[0] = PACKET_TAG(packet + 10, 9);
            packet[1] = 0x2c808080;
            packet[3] = (uint8_t)v[0] << 8 | (uint8_t)u[0];
            packet[7] = (uint8_t)v[1] << 8 | (uint8_t)u[1];
            packet[5] = ((uint8_t)v[2] << 8 | (uint8_t)u[2]) | tpage << 16;
            packet[9] = (uint8_t)v[3] << 8 | (uint8_t)u[3];
            packet += 10;
        } while (angle != 0);
    }
    EndFIBlackHole(packet); /* frame interpolation */
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    if (g_nextPacket != packet) {
        packet[-10] = *ot | 0x09000000;
        *ot = PACKET_LINK(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x800F65B4 */
void MotherZoneFUnit_DrawGlowingSquares(Unit *self)
{
    uint32_t *packet;
    uint16_t *seed;
    uint32_t frameV, angle, tag;
    int i, radius;
    QuadCorner *corners = g_squareCorners;

    if (self->state == 0) {
        for (i = 0, packet = self->data.words; i < 4; i++) {
            *packet++ = NEXT_RANDOM2();
        }
        ENTITY_START_STATE(self, 1);
    }
    radius = self->extra.size;
    frameV = (self->step << 4) & 0xe0;
    packet = g_nextEffectPacket;
    frameV |= frameV << 16;
    /* The corner texture words at 0x1F800160, written through the corner pointer. */
    ((uint32_t *)corners)[40] = frameV + 0xc01fc000;
    ((uint32_t *)corners)[41] = frameV + 0xdf1fdf00;
    corners[0].pad = corners[1].pad = 0;
    for (i = 0, seed = (uint16_t *)self->data.halves; i < 8; i++, seed++) {
        angle = ((i << 7) + (*seed >> 4)) & ANGLE_MASK;
        tag = (signed char)self->spawn.settings.spawnSetting4 | (angle << 16);
        corners[0].x = (SIN(angle) * radius) >> 12;
        corners[0].y = -(*seed & 0xf);
        corners[0].z = -(rcossin_tbl + 1)[angle * 2] * radius >> 12;
        corners[1].y = self->position.y + corners[0].y;
        corners[1].x = self->position.x + corners[0].x;
        corners[1].z = self->position.z + corners[0].z;
        packet[2] = *(uint32_t *)&corners[1].x;
        packet[4] = *(uint32_t *)&corners[1].z;
        corners[1].z = self->position.z - corners[0].z;
        packet[0x16] = *(uint32_t *)&corners[1].x;
        packet[0x18] = *(uint32_t *)&corners[1].z;
        corners[1].x = self->position.x - corners[0].x;
        packet[0xc] = *(uint32_t *)&corners[1].x;
        packet[0xe] = *(uint32_t *)&corners[1].z;
        corners[1].z = self->position.z + corners[0].z;
        packet[0x20] = *(uint32_t *)&corners[1].x;
        packet[0x22] = *(uint32_t *)&corners[1].z;
        packet[1] = packet[0xb] = packet[0x15] = packet[0x1f] = 0x2e808080;
        packet[3] = packet[0xd] = packet[0x17] = packet[0x21] = g_corner0Uv | 0x7dd00000;
        packet[5] = packet[0xf] = packet[0x19] = packet[0x23] = g_corner1Uv | 0x2f0000;
        packet[7] = packet[0x11] = packet[0x1b] = packet[0x25] = g_corner2Uv;
        packet[9] = packet[0x13] = packet[0x1d] = packet[0x27] = g_corner3Uv;
        packet[6] = packet[0x10] = packet[0x1a] = packet[0x24] = tag;
        packet[8] = packet[0x12] = packet[0x1c] = packet[0x26] = 0;
        packet += 0x28;
    }
    g_nextEffectPacket = packet;
    if (++self->step == 16) {
        RemoveUnit(self);
        return;
    }
    self->position.y -= (signed char)self->spawn.settings.spawnSetting;
    self->spawn.settings.spawnSetting -= self->spawn.settings.spawnSetting2;
    self->extra.size += (signed char)self->spawn.settings.spawnSetting3;
}

extern UnitFunc g_motherZoneFSceneEffectVariants[];

/* 0x800F46F0 */
void UpdateMotherZoneFUnit(Unit *self)
{
    ENTITY_HANDLER(self, g_motherZoneFSceneEffectVariants, variant)(self);
}
