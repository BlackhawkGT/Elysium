#include "angles.h"
#include "animation_playback.h"
#include "camera_orbit.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_variant_dispatch.h"
#include "fading_spark_line.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "libgte.h"
#include "model_matrix_work.h"
#include "packet_tags.h"
#include "quad_drawing.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sera_black_hole.h"
#include "sky_effects.h"
#include "ps1_libgte.h"
#include "stage_sparks.h"
#include "struct_copies.h"
#include <INLINE_C.H>
#include "sera_black_hole_steps.h"

extern UnitFunc g_seraBlackHoleStates[];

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

/* 0x800F352C */
void SeraBlackHole_Init(Unit *self)
{
    SeraBlackHoleWork *work = SERA_BLACK_HOLE_WORK(self);
    if (self->step) {
        if (work->verticalSpeed >= 0)
            SERA_BLACK_HOLE_DATA(self)->ringOffset = -((short)work->ringHeight << 4);
        else
            SERA_BLACK_HOLE_DATA(self)->ringOffset = (short)self->subPhase << 4;
    } else {
        if (!work->spawnCount)
            work->spawnCount = 255;
        if (!work->spawnInterval)
            work->spawnInterval = 255;
        SERA_BLACK_HOLE_DATA(self)->nextRing = 0;
    }
    self->state = 1;
}

#define TS(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2)
#define TC(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2 + 1)
/* The projected center of the glow ring. */
#define centerScreenX (*(uint16_t *)FAST_MEMORY(0x1F800120))
#define centerScreenY (*(uint16_t *)FAST_MEMORY(0x1F800122))
#define averageScreenX (*(uint16_t *)FAST_MEMORY(0x1F8001D4))

/* 0x800F53A8 */
void MotherZoneFUnit_DrawRisingSparks(Unit *self)
{
    short *point;
    int n;
    uint32_t color;
    EffectSprite *packet;
    int angle;
    int angleStep;
    RisingSparkWork *spark = g_risingSparkWork;
    short *points;
    points = SPARK_UNIT_DATA(self)->pointArray.coordinates;

    if (self->state == 0) {
        ZeroWordRange(&self->data, &self->data.words[3]);
        spark->point.x = self->position.x;
        spark->point.y = self->position.y;
        spark->point.z = self->position.z;
        n = 0;
        point = points;
        do {
            angle = NEXT_RANDOM2() & ANGLE_MASK;
            point[0] = ((rcossin_tbl[angle * 2] * 384) >> 12) + spark->point.x;
            point[1] = ((NEXT_RANDOM2() & 0xff) - 128) + spark->point.y;
            point[2] = (((rcossin_tbl + 1)[angle * 2] * 384) >> 12) + spark->point.z;
            point += 3;
        } while (++n < 4);
        self->step = (NEXT_RANDOM2() & 0xf) + 40;
        self->phase = NEXT_RANDOM2();
        self->subPhase = NEXT_RANDOM2();
        self->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0xf) + 16;
        self->spawn.settings.spawnSetting2 = 32 - (NEXT_RANDOM2() & 0x1f);
        self->spawn.settings.spawnSetting3 = -((NEXT_RANDOM2() & 0xf) + 16);
        self->spawn.settings.spawnSetting4 = 32 - (NEXT_RANDOM2() & 0x1f);
    }
    if (self->state < (self->step >> 1)) {
        color = (uint32_t)(self->state * 255) / (uint32_t)(self->step >> 1);
    } else {
        color = (uint32_t)(self->step * 255 - self->state * 255) / (uint32_t)(self->step >> 1);
    }
    color = (color << 8) | ((color << 15) & 0xff0000);
    packet = (EffectSprite *)g_nextEffectPacket;
    point = points;
    n = 0;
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
    } while (++n < 4);
    g_nextEffectPacket = (uint32_t *)packet;
    if (++self->state == self->step) {
        RemoveUnit(self);
        return;
    }
    angle = self->phase * 4;
    angleStep = self->subPhase * 4;
    point = points;
    spark->movement.x = (signed char)self->spawn.settings.spawnSetting2 << 4;
    spark->movement.y = (signed char)self->spawn.settings.spawnSetting3 << 4;
    spark->movement.z = (signed char)self->spawn.settings.spawnSetting4 << 4;
    for (n = 0; n < 4; n++) {
        spark->point.x = point[0];
        spark->point.y = point[1];
        spark->point.z = point[2];
        MoveShortPositionAtHeading(&spark->point.x, angle, spark->movement.x, spark->movement.y, spark->movement.z);
        point[0] = spark->point.x;
        point[1] = spark->point.y;
        point[2] = spark->point.z;
        angle += angleStep;
        point += 3;
    }
    self->phase += 2;
    self->subPhase++;
}

/* 0x800F4FA8 */
void MotherZoneFUnit_DrawFadingStreak(Unit *self)
{
    int depths[2];
    uint32_t framesLeft;
    uint32_t *packet;
    FadingSparkLineWork *work = &g_fadingSparkLineWork;

    if (self->state == 0) {
        self->state = 1;
        self->step = 0;
        self->phase = (NEXT_RANDOM2() & 7) + 16;
        self->subPhase = 0;
        self->spawn.settings.spawnSetting = NEXT_RANDOM2() | 0x80;
        self->spawn.settings.spawnSetting2 = NEXT_RANDOM2() | 0x80;
        self->spawn.settings.spawnSetting3 = NEXT_RANDOM2() | 0x80;
        self->spawn.settings.spawnSetting4 = (NEXT_RANDOM2() & 3) + 4;
    }
    framesLeft = self->phase - self->step;
    if (framesLeft == 0) {
        RemoveUnit(self);
        return;
    }
    work->color.word = 0;
    work->color.rgb[0] = (signed char)self->spawn.settings.spawnSetting * framesLeft / self->phase;
    work->color.rgb[1] = (signed char)self->spawn.settings.spawnSetting2 * framesLeft / self->phase;
    work->color.rgb[2] = (signed char)self->spawn.settings.spawnSetting3 * framesLeft / self->phase;
    work->head.x = self->position.x << g_mapScaleShift;
    work->head.y = self->position.y << g_mapScaleShift;
    work->head.z = self->position.z << g_mapScaleShift;
    work->tail.x = self->position.x << g_mapScaleShift;
    work->tail.y = (self->position.y + (signed char)self->spawn.settings.spawnSetting4) << g_mapScaleShift;
    work->tail.z = self->position.z << g_mapScaleShift;
    self->position.y -= (signed char)self->spawn.settings.spawnSetting4;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&work->head);
    gte_rtps();
    gte_stszotz(&depths[0]);
    gte_stsxy(&work->screenHead);
    gte_ldv0(&work->tail);
    gte_rtps();
    gte_stszotz(&depths[1]);
    gte_stsxy(&work->screenTail);
    work->depth = (depths[0] + depths[1]) >> 1;
    if (work->depth > 0) {
        packet = g_nextPacket;
        setDrawTPage(packet, 1, 1, 0x3e);
        packet[0] = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, LINE_G2, x0), &work->screenHead); /* frame interpolation */
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, LINE_G2, x1), &work->screenTail); /* frame interpolation */
        GPU_PACKET_FIELD(packet, LINE_G2, r0) = work->color.word | 0x52000000;
        GPU_PACKET_FIELD(packet, LINE_G2, r1) = 0;
        GPU_PACKET_FIELD(packet, LINE_G2, tag) = g_orderingTable[work->depth] | 0x4000000;
        packet += GPU_PACKET_WORDS(LINE_G2);
        g_orderingTable[work->depth] = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
    self->step++;
}

/* 0x800F472C */
void MotherZoneFUnit_DrawBlueFlashBurst(Unit *self)
{
    QuadDrawing *quad = &quadDrawing;
    uint32_t brightness;
    int i;
    int count;
    uint32_t *packet;
    Unit *spark;
    uint32_t angle;

    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
    }
    brightness = 64 - self->step;
    if (brightness == 0) {
        RemoveUnit(self);
        return;
    }
    quad->colors[0].value = 0;
    quad->colors[0].channels.r = brightness >> 1;
    quad->colors[0].channels.g = brightness * 128 >> 6;
    quad->colors[0].channels.b = brightness * 255 >> 6;
    quad->colors[1].value = quad->colors[7].value = 0;
    quad->colors[1].channels.r = (quad->colors + 7)->channels.r = (uint32_t)quad->colors[0].channels.r * 28 >> 5;
    quad->colors[1].channels.g = (quad->colors + 7)->channels.g = (uint32_t)quad->colors[0].channels.g * 28 >> 5;
    quad->colors[1].channels.b = (quad->colors + 7)->channels.b = (uint32_t)quad->colors[0].channels.b * 28 >> 5;
    quad->colors[2].value = quad->colors[6].value = 0;
    quad->colors[2].channels.r = (quad->colors + 6)->channels.r = (uint32_t)quad->colors[0].channels.r * 24 >> 5;
    quad->colors[2].channels.g = (quad->colors + 6)->channels.g = (uint32_t)quad->colors[0].channels.g * 24 >> 5;
    quad->colors[2].channels.b = (quad->colors + 6)->channels.b = (uint32_t)quad->colors[0].channels.b * 24 >> 5;
    quad->colors[3].value = quad->colors[5].value = 0;
    quad->colors[3].channels.r = (quad->colors + 5)->channels.r = (uint32_t)quad->colors[0].channels.r * 20 >> 5;
    quad->colors[3].channels.g = (quad->colors + 5)->channels.g = (uint32_t)quad->colors[0].channels.g * 20 >> 5;
    quad->colors[3].channels.b = (quad->colors + 5)->channels.b = (uint32_t)quad->colors[0].channels.b * 20 >> 5;
    quad->colors[4].value = 0;
    quad->colors[4].channels.r = (uint32_t)quad->colors[0].channels.r * 16 >> 5;
    quad->colors[4].channels.g = (uint32_t)quad->colors[0].channels.g * 16 >> 5;
    quad->colors[4].channels.b = (uint32_t)quad->colors[0].channels.b * 16 >> 5;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    for (i = 0; i < 64; i++) {
        if (i == 0) {
            quad->corners->x = (quad->corners + 1)->x = (self->position.x + (TS(self->step << 6) * 3 >> 7))
                                                        << g_mapScaleShift;
            quad->corners->z = (quad->corners + 1)->z = (self->position.z + (-TC(self->step << 6) * 3 >> 7))
                                                        << g_mapScaleShift;
            (quad->corners + 2)->x = (quad->corners + 3)->x = (self->position.x + (TS((self->step + 1) << 6) * 3 >> 7))
                                                              << g_mapScaleShift;
            (quad->corners + 2)->z = (quad->corners + 3)->z = (self->position.z + (-TC((self->step + 1) << 6) * 3 >> 7))
                                                              << g_mapScaleShift;
            quad->corners->y = (quad->corners + 2)->y = (self->position.y - 320) << g_mapScaleShift;
            (quad->corners + 1)->y = (quad->corners + 3)->y = self->position.y << g_mapScaleShift;
            gte_ldv3c(quad->corners);
            gte_rtpt();
        } else {
            (quad->corners + 2)->x = (quad->corners + 3)->x =
                (self->position.x + (TS((i + 1 + self->step) << 6) * 3 >> 7)) << g_mapScaleShift;
            (quad->corners + 2)->z = (quad->corners + 3)->z =
                (self->position.z + (-TC((i + 1 + self->step) << 6) * 3 >> 7)) << g_mapScaleShift;
            (quad->corners + 2)->y = (self->position.y - 320) << g_mapScaleShift;
            (quad->corners + 3)->y = self->position.y << g_mapScaleShift;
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
            if (quad->depth > 0) {
                packet = g_nextPacket;
                setDrawTPage(packet, 1, 1, 0x3e);
                packet[0] = PACKET_TAG(packet + 2, 1);
                packet += 2;
                CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
                CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
                CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
                CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
                packet[1] = 0x3a000000;
                packet[3] = (quad->colors + (i & 7))->value;
                packet[5] = 0;
                packet[7] = (quad->colors + ((i + 1) & 7))->value;
                packet[0] = g_orderingTable[quad->depth] | 0x08000000;
                g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
                packet += 9;
                g_nextPacket = packet;
            }
        }
    }
    if (self->step < 32) {
        count = self->step == 0 ? 16 : 2;
        for (i = 0; i < count; i++) {
            spark = CreateStageUnit();
            if (spark != 0) {
                spark->flags = 3;
                spark->type = 0x24;
                spark->variant = 1;
                spark->spawnFlags |= 6;
                angle = NEXT_RANDOM2() & ANGLE_MASK;
                spark->position.x = self->position.x + (TS(angle) * 3 >> 7);
                if (count == 2) {
                    spark->position.y = self->position.y - (NEXT_RANDOM2() & 0x1f);
                } else {
                    spark->position.y = self->position.y - ((NEXT_RANDOM2() & 0x3f) + 64);
                }
                spark->position.z = self->position.z + (TC(angle) * 3 >> 7);
                spark->extra.heading = 0;
            }
        }
    }
    self->step++;
}

/* 0x800F5884 */
void MotherZoneFUnit_DrawSpinningRing(Unit *self)
{
    QuadDrawing *quad = &quadDrawing;
    MATRIX matrix;
    uint32_t brightness;
    int radius;
    int size;  /* the spark sprite's half width, then the ring's inner radius */
    int value; /* a spark's age, then the ring's start angle */
    int distance;
    int angle; /* also holds a spark's starting distance for a moment */
    int i;
    uint32_t *packet;

    switch (self->state) {
        case 0:
            if (self->step == 0) {
                ZeroWordRange(&self->data, &self->data.words[3]);
                self->step = 1;
                self->phase = 1;
                self->subPhase = 0;
            }
            brightness = self->phase << 5;
            if (brightness >= 256) {
                brightness = 255;
            }
            radius = self->phase << 5;
            if (self->phase == 7) {
                ENTITY_SET_STATE(self, 1);
            } else {
                self->phase++;
            }
            break;
        case 1:
            if (self->step == 0) {
                self->step = 1;
                self->phase = 0;
            }
            brightness = 255;
            radius = 256;
            if (++self->phase == 80 || self->spawn.owner->subPhase == 0) {
                ENTITY_SET_STATE(self, 2);
            }
            break;
        default:
            if (self->step == 0) {
                self->step = 1;
                self->phase = 0;
            }
            if (self->phase == 7) {
                RemoveUnit(self);
                return;
            }
            self->phase++;
            brightness = (8 - self->phase) << 5;
            if (brightness >= 256) {
                brightness = 255;
            }
            radius = (self->phase + 8) << 5;
            break;
    }
    if (self->state < 2) {
        if (self->subPhase < 16) {
            self->subPhase++;
        }
        for (i = 0; i < self->subPhase; i++) {
            if (SPARK_UNIT_DATA(self)->spinningRing.sparks[i] == 0) {
                SPARK_UNIT_DATA(self)->spinningRing.sparks[i] = (NEXT_RANDOM2() & 0x70) | 0x80;
            }
        }
    }
    quad->colors[0].value = brightness;
    quad->colors[2].value = brightness;
    quad->colors[0].channels.g = quad->colors[0].channels.r >> 1;
    quad->colors[2].channels.g = quad->colors[2].channels.r >> 2;
    quad->colors[1].value = 0;
    quad->colors[1].channels.r = ((uint32_t)quad->colors[0].channels.r + quad->colors[2].channels.r) >> 1;
    quad->colors[1].channels.g = ((uint32_t)quad->colors[0].channels.g + quad->colors[2].channels.g) >> 1;
    quad->colors[1].channels.b = ((uint32_t)quad->colors[0].channels.b + quad->colors[2].channels.b) >> 1;
    quad->colors[3].value = quad->colors[1].value;
    size = ProjectRenderVector(&self->position.x, 4, 0) + 1;
    matrix = g_viewMatrix;
    ApplyMatrix(&g_viewMatrix, (SVECTOR *)&self->position, (VECTOR *)&quad->rotatedX);
    matrix.translation[0] = g_viewMatrix.translation[0] + quad->rotatedX;
    matrix.translation[1] = g_viewMatrix.translation[1] + quad->rotatedY;
    matrix.translation[2] = g_viewMatrix.translation[2] + quad->rotatedZ;
    gte_SetRotMatrix(&matrix);
    gte_SetTransMatrix(&matrix);
    for (i = 0; i < 16; i++) {
        if (SPARK_UNIT_DATA(self)->spinningRing.sparks[i] & 0x80) {
            value = SPARK_UNIT_DATA(self)->spinningRing.sparks[i] & 0xf;
            if (value == 0xf) {
                SPARK_UNIT_DATA(self)->spinningRing.sparks[i] &= 0x7f;
            } else {
                SPARK_UNIT_DATA(self)->spinningRing.sparks[i] =
                    (SPARK_UNIT_DATA(self)->spinningRing.sparks[i] & 0xf0) | (value + 1);
            }
            quad->colors[4].value = 0;
            quad->colors[4].channels.r = (value < 8 ? value + 1 : 16 - value) << 4;
            quad->colors[4].channels.g = quad->colors[4].channels.r >> 1;
            angle = ((SPARK_UNIT_DATA(self)->spinningRing.sparks[i] & 0x70) >> 3) + 48;
            distance = (value * radius >> 5) + angle;
            quad->corners->y = -(value << 4);
            angle = (g_frameCounter + (SPARK_UNIT_DATA(self)->spinningRing.sparks[i] & 0x70) + i) << 5;
            quad->corners->x = TS(angle) * distance >> 12;
            quad->corners->z = -TC(angle) * distance >> 12;
            gte_ldv0(quad->corners);
            gte_rtps();
            FIPointPiece(i, value == 0); /* frame interpolation */
            gte_stsxy(&quad->midpoints[0]);
            gte_stflg(&g_polygonFirstHalfFacing);
            if ((g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) == 0 && centerScreenY < 240 && !PAST_SCREEN_SIDES(centerScreenX)) { /* widescreen */
                gte_stszotz(&quad->depth);
                if (quad->depth > 0) {
                    packet = g_nextPacket;
                    quad->screenCorners[0] = quad->screenCorners[1] = quad->screenCorners[2] = quad->screenCorners[3] =
                        quad->midpoints[0];
                    HookCornersMadeFrom(packet, 15, &quad->midpoints[0]); /* frame interpolation */
                    packet[1] = quad->colors[4].value | 0x2e000000;
                    screenCornerXUnsigned(0) -= size;
                    screenCornerYUnsigned(0) -= size;
                    screenCornerXUnsigned(1) += size;
                    screenCornerYUnsigned(1) -= size;
                    screenCornerXUnsigned(2) -= size;
                    screenCornerYUnsigned(2) += size;
                    screenCornerXUnsigned(3) += size;
                    screenCornerYUnsigned(3) += size;
                    packet[2] = quad->screenCorners[0];
                    packet[4] = quad->screenCorners[1];
                    packet[6] = quad->screenCorners[2];
                    packet[8] = quad->screenCorners[3];
                    packet[3] = 0x7d502020;
                    packet[5] = 0x2f203f;
                    packet[7] = 0x3f20;
                    packet[9] = 0x3f3f;
                    packet[0] = g_orderingTable[quad->depth] | 0x09000000;
                    g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
                    packet += 10;
                    g_nextPacket = packet;
                }
            }
            if (!(SPARK_UNIT_DATA(self)->spinningRing.sparks[i] & 0x80)) {
                SPARK_UNIT_DATA(self)->spinningRing.sparks[i] = 0;
            }
        }
    }
    size = radius >> 1;
    quad->corners->x = quad->corners->y = quad->corners->z = 0;
    value = g_frameCounter << 7;
    gte_ldv0(quad->corners);
    gte_rtps();
    FIPointPiece(16, 0); /* frame interpolation */
    gte_stsxy(&quad->midpoints[0]);
    if (centerScreenY >= 360 && centerScreenX >= 480) {
        quad->cornerDepths[0] = 0;
    } else {
        gte_stszotz(&quad->cornerDepths[0]);
    }
    quad->corners->y = (quad->corners + 2)->y = -(size >> 1);
    (quad->corners + 1)->y = (quad->corners + 3)->y = 0;
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            quad->corners->x = TS(value) * radius >> 12;
            quad->corners->z = -TC(value) * radius >> 12;
            (quad->corners + 1)->x = TS(value) * size >> 12;
            (quad->corners + 1)->z = -TC(value) * size >> 12;
            (quad->corners + 2)->x = TS(value + 256) * radius >> 12;
            (quad->corners + 2)->z = -TC(value + 256) * radius >> 12;
            (quad->corners + 3)->x = TS(value + 256) * size >> 12;
            (quad->corners + 3)->z = -TC(value + 256) * size >> 12;
            gte_ldv3c(quad->corners);
            gte_rtpt();
        } else {
            (quad->corners + 2)->x = TS(((i + 1) << 8) + value) * radius >> 12;
            (quad->corners + 2)->z = -TC(((i + 1) << 8) + value) * radius >> 12;
            (quad->corners + 3)->x = TS(((i + 1) << 8) + value) * size >> 12;
            (quad->corners + 3)->z = -TC(((i + 1) << 8) + value) * size >> 12;
            gte_ldv0(quad->corners + 2);
            gte_rtps();
        }
        gte_stflg(&g_polygonFirstHalfFacing);
        gte_ldv0(quad->corners + 3);
        gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&quad->screenCorners[3]);
        if (quad->cornerDepths[0] != 0) {
            packet = g_nextPacket;
            setDrawTPage(packet, 1, 1, 0x3e);
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet += 2;
            CopyScreenPoint(&packet[2], &quad->screenCorners[1]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &quad->screenCorners[3]); /* frame interpolation */
            CopyScreenPoint(&packet[6], &quad->midpoints[0]); /* frame interpolation */
            packet[1] = (quad->colors + (i & 3))->value | 0x32000000;
            packet[3] = (quad->colors + ((i + 1) & 3))->value;
            packet[5] = 0;
            packet[0] = g_orderingTable[quad->cornerDepths[0]] | 0x06000000;
            g_orderingTable[quad->cornerDepths[0]] = PACKET_ADDRESS(g_nextPacket);
            packet += 7;
            g_nextPacket = packet;
        }
        gte_stflg(&g_polygonSecondHalfFacing);
        if ((g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) == 0 &&
            (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) == 0 &&
            (screenCornerYUnsigned(0) < 240 || screenCornerYUnsigned(1) < 240 || screenCornerYUnsigned(2) < 240 ||
             screenCornerYUnsigned(3) < 240 ||
             (g_polygonAverageScreenY =
                  (screenCornerY(0) + screenCornerY(1) + screenCornerY(2) + screenCornerY(3)) >> 2) < 240) &&
            (g_screenExtraWidth > 0 || screenCornerXUnsigned(0) < 320 || screenCornerXUnsigned(1) < 320 || screenCornerXUnsigned(2) < 320 || /* widescreen */
             screenCornerXUnsigned(3) < 320 ||
             (averageScreenX = (screenCornerX(0) + screenCornerX(1) + screenCornerX(2) + screenCornerX(3)) >> 2) <
                 320)) {
            gte_avsz4();
            gte_stotz(&quad->cornerDepths[1]);
            if (quad->cornerDepths[1] > 0) {
                packet = g_nextPacket;
                setDrawTPage(packet, 1, 1, 0x3e);
                packet[0] = PACKET_TAG(packet + 2, 1);
                packet += 2;
                CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
                CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
                CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
                CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
                packet[1] = 0x3a000000;
                packet[3] = (quad->colors + (i & 3))->value;
                packet[5] = 0;
                packet[7] = (quad->colors + ((i + 1) & 3))->value;
                packet[0] = g_orderingTable[quad->cornerDepths[1]] | 0x08000000;
                g_orderingTable[quad->cornerDepths[1]] = PACKET_ADDRESS(g_nextPacket);
                packet += 9;
                g_nextPacket = packet;
            }
        }
    }
}

/* 0x800F35B0 */
void SeraBlackHole_RunStep(Unit *self)
{
    g_seraBlackHoleSteps[self->step](self);
}

/* 0x800F34F0 */
void UpdateSeraBlackHole(Unit *self)
{
    g_seraBlackHoleStates[self->state](self);
}
