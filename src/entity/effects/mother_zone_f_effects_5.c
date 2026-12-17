#include "frame_counter.h"
#include "ps1_libgte.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "stage_sparks.h"
#include "angles.h"
#include "packet_tags.h"
#include "effect_sprite.h"
#include <INLINE_C.H>
#include "camera_orbit.h"
#include "fading_spark_line.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "random.h"
#include "animation_playback.h"
#include "libgte.h"
#include "quad_drawing.h"
#include "entity_allocators.h"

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
