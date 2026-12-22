#include "camera_orbit.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gray_particle_colors.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include "struct_copies.h"
#include "white_flash.h"
#include <INLINE_C.H>

/* 0x80100570 */
void GrayParticleBurst_Init(SmallEntity *self)
{
    int variant;
    int16_t *ownerIndex = &self->extra.ownerIndex;
    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    data->extra.streak.angle = (short)(signed char)self->spawn.settings.spawnSetting3;
    data->extra.streak.length = (short)(signed char)self->spawn.settings.spawnSetting4;
    data->extra.watch.angle = self->step;
    data->extra.watch.turn = self->phase;
    data->extra.watch.signal = self->subPhase;
    variant = self->variant;
    self->state = 1;
    self->phase = 0;
    switch (variant) {
        case 1:
            *ownerIndex -= MODEL_FIRST_INDEX;
            break;
        case 2:
            *ownerIndex -= OBJECT_FIRST_INDEX;
            return;
        case 3:
            *ownerIndex -= ACTOR_FIRST_INDEX;
            return;
    }
}

/* 0x80100640 */
void GrayParticleBurst_FadeAndDraw(SmallEntity *self)
{
    PaddedShortVector point;
    PaddedShortVector side;
    PaddedShortVector top;
    PaddedShortVector widths[2];
    ScreenPoint screenPoints[6];
    LongVector viewPosition;
    uint32_t colors[2];
    TexturePageAndGouraudQuadBlock *packet;
    uint32_t *ot;
    int depth;
    uint16_t stepLength;
    uint16_t width;
    short height;
    int bend;
    short riseStep;
    uint8_t bendIndex;
    uint8_t angle;
    uint8_t turn;
    signed char growing;
    uint8_t facing;
    short cosine;
    short sine;
    SmallEffectData *data = SMALL_EFFECT_DATA(self);

    switch (self->phase) {
        case 0:
            self->phase++;
        case 1:
            MakeGrayShadeColors(colors, data->extra.burst.fadeLevel);
            if (--data->extra.burst.fadeLevel == 0) {
                self->phase++;
            }
            break;
        case 2:
            RemoveSmallEntity(self);
            return;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    switch (self->variant) {
        case 1:
            self->position.x += g_models[self->extra.ownerIndex].position.components.x.parts.units -
                                g_models[self->extra.ownerIndex].previousPosition.x.parts.units;
            self->position.y += g_models[self->extra.ownerIndex].position.components.y.parts.units -
                                g_models[self->extra.ownerIndex].previousPosition.y.parts.units;
            self->position.z += g_models[self->extra.ownerIndex].position.components.z.parts.units -
                                g_models[self->extra.ownerIndex].previousPosition.z.parts.units;
            break;
        case 2:
            self->position.x += g_objects[self->extra.ownerIndex].position.components.x.parts.units -
                                g_objects[self->extra.ownerIndex].previousPosition.x.parts.units;
            self->position.y += g_objects[self->extra.ownerIndex].position.components.y.parts.units -
                                g_objects[self->extra.ownerIndex].previousPosition.y.parts.units;
            self->position.z += g_objects[self->extra.ownerIndex].position.components.z.parts.units -
                                g_objects[self->extra.ownerIndex].previousPosition.z.parts.units;
            break;
        case 3:
            self->position.x += g_actors[self->extra.ownerIndex].position.components.x.parts.units -
                                g_actors[self->extra.ownerIndex].previousPosition.x.parts.units;
            self->position.y += g_actors[self->extra.ownerIndex].position.components.y.parts.units -
                                g_actors[self->extra.ownerIndex].previousPosition.y.parts.units;
            self->position.z += g_actors[self->extra.ownerIndex].position.components.z.parts.units -
                                g_actors[self->extra.ownerIndex].previousPosition.z.parts.units;
            break;
    }
    point = *(PaddedShortVector *)&self->position;
    point.x <<= g_mapScaleShift;
    point.y <<= g_mapScaleShift;
    point.z <<= g_mapScaleShift;
    top = point;
    top.y += *(uint16_t *)&self->spawn.values.spawnValue << g_mapScaleShift;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48) {
        return;
    }
    gte_rtps();
    gte_stsxy(&screenPoints[0]);
    (CopyScreenPoint(&screenPoints[1], &screenPoints[0]), CopyScreenPoint(&screenPoints[2], &screenPoints[0]), CopyScreenPoint(&screenPoints[3], &screenPoints[0]), CopyScreenPoint(&screenPoints[4], &screenPoints[0]), CopyScreenPoint(&screenPoints[5], &screenPoints[0])); /* frame interpolation */
    stepLength = data->extra.burst.stepLength;
    packet = (TexturePageAndGouraudQuadBlock *)g_nextPacket;
    riseStep = *(uint16_t *)&self->spawn.values.spawnValue >> 5;
    bendIndex = NEXT_RANDOM2() & 0x1f;
    facing = 64 - ((g_player.rotation.heading & 0xfff) >> 6);
    turn = data->extra.burst.turn - (NEXT_RANDOM2() & 3);
    cosine = g_cosTable64[facing & 0x3f];
    sine = g_sinTable64[facing & 0x3f];
    widths[0].x = data->extra.burst.width * cosine >> 12;
    widths[0].z = data->extra.burst.width * sine >> 12;
    widths[1].x = (data->extra.burst.width >> 3) * cosine >> 12;
    widths[1].z = (data->extra.burst.width >> 3) * sine >> 12;
    height = 0;
    growing = 1;
    angle = (NEXT_RANDOM2() & 3) + data->extra.burst.angle;
    angle += turn;
    do {
        bend = g_stripBends[bendIndex & 0x1f];
        cosine = g_cosTable64[angle + bend & 0x3f];
        sine = g_sinTable64[angle + bend & 0x3f];
        point.x += stepLength * cosine >> 12;
        point.z += stepLength * sine >> 12;
        point.y += riseStep << bend;
        bendIndex++;
        height += riseStep << bend;
        angle += turn;
        if (height > *(uint16_t *)&self->spawn.values.spawnValue) {
            growing = 0;
            point.y = top.y;
        }
        side.y = point.y;
        if ((uint16_t)(screenPoints[0].x + 32 + g_screenExtraWidth) > 352 + 2 * g_screenExtraWidth || (uint16_t)(screenPoints[0].y + 256) > 496) { /* widescreen */
            side.x = point.x + widths[0].x;
            side.z = point.z + widths[0].z;
            gte_ldv0(&side);
            gte_rtps();
            gte_stsxy(&screenPoints[1]);
            gte_ldv0(&point);
            gte_rtps();
            gte_stsxy(&screenPoints[0]);
            side.x = point.x - widths[0].x;
            side.z = point.z - widths[0].z;
            gte_ldv0(&side);
            gte_rtps();
            gte_stsxy(&screenPoints[2]);
            CopyScreenPoint(&screenPoints[5], &screenPoints[0]); /* frame interpolation */
            side.x = point.x + widths[1].x;
            side.z = point.z + widths[1].z;
            gte_ldv0(&side);
            gte_rtps();
            gte_stsxy(&screenPoints[3]);
            side.x = point.x - widths[1].x;
            side.z = point.z - widths[1].z;
            gte_ldv0(&side);
            gte_rtps();
            gte_stsxy(&screenPoints[4]);
        } else {
            packet->page.code[0] = 0xe1000220;
            packet->page.tag = PACKET_TAG(&packet->gouraudQuad, 1);
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = 0x3a000000;
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &screenPoints[1]); /* frame interpolation */
            side.x = point.x + widths[0].x;
            side.z = point.z + widths[0].z;
            gte_ldv0(&side);
            gte_rtps();
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[0];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &screenPoints[0]); /* frame interpolation */
            gte_stsxy(&screenPoints[1]);
            gte_ldv0(&point);
            gte_rtps();
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = 0;
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &screenPoints[1]); /* frame interpolation */
            gte_stsxy(&screenPoints[0]);
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[0];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &screenPoints[0]); /* frame interpolation */
            gte_avsz4();
            gte_stszotz(&depth);
            ot = &g_orderingTable[depth];
            packet->gouraudQuad.tag = *ot | 0x8000000;
            *ot = PACKET_ADDRESS(packet);
            packet++;
            packet->page.code[0] = 0xe1000220;
            packet->page.tag = PACKET_TAG(&packet->gouraudQuad, 1);
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = 0x3a000000;
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &screenPoints[2]); /* frame interpolation */
            side.x = point.x - widths[0].x;
            side.z = point.z - widths[0].z;
            gte_ldv0(&side);
            gte_rtps();
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[0];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &screenPoints[5]); /* frame interpolation */
            gte_stsxy(&screenPoints[2]);
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = 0;
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &screenPoints[2]); /* frame interpolation */
            CopyScreenPoint(&screenPoints[5], &screenPoints[0]); /* frame interpolation */
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[0];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &screenPoints[5]); /* frame interpolation */
            gte_avsz4();
            gte_stszotz(&depth);
            ot = &g_orderingTable[depth];
            packet->gouraudQuad.tag = *ot | 0x8000000;
            *ot = PACKET_ADDRESS(packet);
            packet++;
            packet->page.code[0] = 0xe1000220;
            packet->page.tag = PACKET_TAG(&packet->gouraudQuad, 1);
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = colors[1] | 0x3a000000;
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &screenPoints[3]); /* frame interpolation */
            side.x = point.x + widths[1].x;
            side.z = point.z + widths[1].z;
            gte_ldv0(&side);
            gte_rtps();
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[1];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &screenPoints[4]); /* frame interpolation */
            gte_stsxy(&screenPoints[3]);
            side.x = point.x - widths[1].x;
            side.z = point.z - widths[1].z;
            gte_ldv0(&side);
            gte_rtps();
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = colors[1];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &screenPoints[3]); /* frame interpolation */
            gte_stsxy(&screenPoints[4]);
            PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[1];
            CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &screenPoints[4]); /* frame interpolation */
            gte_avsz4();
            gte_stszotz(&depth);
            ot = &g_orderingTable[depth];
            packet->gouraudQuad.tag = *ot | 0x8000000;
            *ot = PACKET_ADDRESS(packet);
            packet++;
        }
    } while (growing);
    g_nextPacket = (uint32_t *)packet;
    if (data->extra.burst.fadeLevel < 7) {
        width = data->extra.burst.width;
        width -= width >> 1;
        width -= width >> 1;
        data->extra.burst.width = width;
    }
}

/* 0x8010121C */
void MakeGrayShadeColors(uint32_t *colors, unsigned level)
{
    unsigned scaled;
    unsigned value;
    if (level > 7) {
        level = 7;
    }
    scaled = (colors[0] = level << 5);
    scaled *= 255;
    value = scaled >> 8;
    colors[1] = value | (value << 8) | (value << 16);
    value = scaled >> 8;
    colors[0] = (value >> 1) | ((value & 0xfe) << 7) | (value << 16);
}

/* 0x800EE46C */
void WhiteFlash_Init(SmallEntity *self)
{
    uint8_t variant;
    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    variant = self->variant;
    switch (variant) {
        case 0:
            self->state = 1;
            break;
        case 1:
            self->position.x = 0;
            self->position.y = 0;
            self->position.z = 192;
        case 2:
            self->state = 2;
            break;
    }
    ENTITY_RESET_PHASE(self);
    self->spawnFlags |= SPAWN_LATE_UPDATE;
    data->extra.glow.drift = *(uint16_t *)&self->spawn.values.spawnValue >> 4;
    data->extra.glow.fade = 0;
    data->extra.glow.spike = NEXT_RANDOM2() & 0xf;
}

/* 0x800EEC58 */
void WhiteFlash_DrawFadingRing(SmallEntity *self)
{
    FlashFinishPoint point;
    ScreenPoint screenPoints[3];
    FlashFinishPosition viewPosition;
    int matrix[8];
    uint32_t colors[2];
    TexturePageAndGouraudTriangleBlock *packet;
    uint16_t ringRadius;
    int angle;
    signed char segmentsLeft;

    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    switch (self->phase) {
        case 0:
            data->extra.watch.grayLevel = 7;
            self->phase++;
        case 1:
            MakeGrayLevelColors(colors, data->extra.watch.grayLevel);
            if (--data->extra.watch.grayLevel == 0) {
                self->phase++;
            }
            break;
        case 2:
            RemoveSmallEntity(self);
            return;
    }
    if (self->variant == 2) {
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        point = *(FlashFinishPoint *)&self->position;
        point.x <<= g_mapScaleShift;
        point.y <<= g_mapScaleShift;
        point.z <<= g_mapScaleShift;
        gte_ldv0(&point);
        gte_rt();
        gte_stlvnl(&viewPosition);
        gte_rtps();
        gte_stsxy(&screenPoints[2]);
        matrix[0] = 4096;
        matrix[1] = 0;
        matrix[2] = 4096;
        matrix[3] = 0;
        matrix[4] = 4096;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
    } else {
        matrix[0] = 4096;
        matrix[1] = 0;
        matrix[2] = 4096;
        matrix[3] = 0;
        matrix[4] = 4096;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        point = *(FlashFinishPoint *)&self->position;
        gte_ldv0(&point);
        gte_rt();
        gte_stlvnl(&viewPosition);
        gte_rtps();
        gte_stsxy(&screenPoints[2]);
    }
    packet = (TexturePageAndGouraudTriangleBlock *)g_nextPacket;
    ringRadius = (uint16_t)(viewPosition.z * 320 / 384);
    point.x = ((ringRadius * g_cosTable64[0]) >> 12) + viewPosition.x;
    point.y = ((ringRadius * g_sinTable64[0]) >> 12) + viewPosition.y;
    point.z = viewPosition.z;
    gte_ldv0(&point);
    gte_rtps();
    gte_stsxy(&screenPoints[0]);
    segmentsLeft = 16;
    angle = 4;
    do {
        int otz;
        uint32_t *slot;
        segmentsLeft--;
        packet->page.code[0] = 0xe1000220;
        packet->page.tag = PACKET_TAG(&packet->gouraudTriangle, 1);
        PRIM_RGBC(&packet->gouraudTriangle) = 0x32000000;
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 0), &screenPoints[0]); /* frame interpolation */
        PRIM_VERTEX_COLOR(&packet->gouraudTriangle, 1) = colors[1];
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 1), &screenPoints[2]); /* frame interpolation */
        point.x = ((ringRadius * g_cosTable64[angle & 0x3f]) >> 12) + viewPosition.x;
        point.y = ((ringRadius * g_sinTable64[angle & 0x3f]) >> 12) + viewPosition.y;
        point.z = viewPosition.z;
        gte_ldv0(&point);
        gte_rtps();
        angle += 4;
        gte_stsxy(&screenPoints[1]);
        CopyScreenPoint(&screenPoints[0], &screenPoints[1]); /* frame interpolation */
        PRIM_VERTEX_COLOR(&packet->gouraudTriangle, 2) = 0;
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 2), &screenPoints[1]); /* frame interpolation */
        gte_avsz4();
        gte_stszotz(&otz);
        slot = &g_orderingTable[otz];
        packet->gouraudTriangle.tag = *slot | 0x6000000;
        *slot = PACKET_ADDRESS(packet);
        packet++;
    } while (segmentsLeft != 0);
    g_nextPacket = (uint32_t *)packet;
}

/* 0x800F4068 */
void WhiteFlash_DrawSpikedRing(SmallEntity *self)
{
    FlashFinishPoint point;
    ScreenPoint screenPoints[3];
    FlashFinishPosition viewPosition;
    int matrix[8];
    uint32_t colors[2];
    int otz;
    uint32_t *slot;
    TexturePageAndGouraudTriangleBlock *packet;
    uint16_t ringRadius;
    short angle;
    signed char segmentsLeft;
    uint16_t spikeLength;
    uint8_t spikeIndex;
    uint8_t jitter;

    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    switch (self->phase) {
        case 0:
            data->extra.glow.fade = 4;
            self->phase++;
            data->extra.glow.spike = NEXT_RANDOM2() & 0xf;
        case 1:
            self->spawn.values.spawnValue += data->extra.glow.drift;
            MakeGrayLevelColors(colors, data->extra.glow.fade + 3);
            if (--data->extra.glow.fade != 0) {
                break;
            }
            data->extra.glow.fade = 3;
            data->extra.glow.spike += 10;
            *(uint16_t *)&data->extra.glow.drift >>= 1;
            self->phase++;
            break;
        case 2:
            self->spawn.values.spawnValue -= data->extra.glow.drift;
            MakeGrayLevelColors(colors, data->extra.glow.fade);
            if (--data->extra.glow.fade != 0) {
                break;
            }
            self->phase++;
            break;
        case 3:
            RemoveSmallEntity(self);
            return;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    point = *(FlashFinishPoint *)&self->position;
    point.x <<= g_mapScaleShift;
    point.y <<= g_mapScaleShift;
    point.z <<= g_mapScaleShift;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&viewPosition);
    gte_rtps();
    gte_stsxy(&screenPoints[2]);
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    ringRadius = *(uint16_t *)&self->spawn.values.spawnValue << g_mapScaleShift;
    packet = (TexturePageAndGouraudTriangleBlock *)g_nextPacket;
    point.x = ((ringRadius * g_cosTable64[0]) >> 12) + viewPosition.x;
    point.y = ((ringRadius * g_sinTable64[0]) >> 12) + viewPosition.y;
    point.z = viewPosition.z;
    gte_ldv0(&point);
    gte_rtps();
    gte_stsxy(&screenPoints[0]);
    segmentsLeft = 16;
    angle = 4;
    do {
        segmentsLeft--;
        packet->page.code[0] = 0xe1000220;
        packet->page.tag = PACKET_TAG(&packet->gouraudTriangle, 1);
        PRIM_RGBC(&packet->gouraudTriangle) = 0x32000000;
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 0), &screenPoints[0]); /* frame interpolation */
        PRIM_VERTEX_COLOR(&packet->gouraudTriangle, 1) = colors[1];
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 1), &screenPoints[2]); /* frame interpolation */
        point.x = ((ringRadius * g_cosTable64[angle & 0x3f]) >> 12) + viewPosition.x;
        point.y = ((ringRadius * g_sinTable64[angle & 0x3f]) >> 12) + viewPosition.y;
        point.z = viewPosition.z;
        gte_ldv0(&point);
        gte_rtps();
        angle += 4;
        gte_stsxy(&screenPoints[1]);
        CopyScreenPoint(&screenPoints[0], &screenPoints[1]); /* frame interpolation */
        PRIM_VERTEX_COLOR(&packet->gouraudTriangle, 2) = 0;
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 2), &screenPoints[1]); /* frame interpolation */
        gte_avsz4();
        gte_stszotz(&otz);
        slot = &g_orderingTable[otz];
        packet->gouraudTriangle.tag = *slot | 0x6000000;
        *slot = PACKET_ADDRESS(packet);
        packet++;
    } while (segmentsLeft != 0);
    spikeIndex = data->extra.glow.spike;
    spikeLength = ringRadius >> 4;
    point.x = (((ringRadius + (spikeLength << g_ringSpikeLengthShifts[spikeIndex & 0xf])) * g_cosTable64[0]) >> 12) +
              viewPosition.x;
    point.y = (((ringRadius + (spikeLength << g_ringSpikeLengthShifts[spikeIndex & 0xf])) * g_sinTable64[0]) >> 12) +
              viewPosition.y;
    point.z = viewPosition.z;
    gte_ldv0(&point);
    gte_rtps();
    gte_stsxy(&screenPoints[0]);
    spikeIndex++;
    segmentsLeft = 16;
    angle = 4;
    do {
        segmentsLeft--;
        packet->page.code[0] = 0xe1000220;
        packet->page.tag = PACKET_TAG(&packet->gouraudTriangle, 1);
        PRIM_RGBC(&packet->gouraudTriangle) = 0x32000000;
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 0), &screenPoints[0]); /* frame interpolation */
        PRIM_VERTEX_COLOR(&packet->gouraudTriangle, 1) = colors[0];
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 1), &screenPoints[2]); /* frame interpolation */
        if (segmentsLeft != 0) {
            jitter = NEXT_RANDOM2() & 3;
        } else {
            jitter = 0;
        }
        point.x = (((ringRadius + (spikeLength << g_ringSpikeLengthShifts[spikeIndex & 0xf])) *
                    g_cosTable64[(jitter + angle) & 0x3f]) >>
                   12) +
                  viewPosition.x;
        point.y = (((ringRadius + (spikeLength << g_ringSpikeLengthShifts[spikeIndex & 0xf])) *
                    g_sinTable64[(jitter + angle) & 0x3f]) >>
                   12) +
                  viewPosition.y;
        point.z = viewPosition.z;
        spikeIndex++;
        gte_ldv0(&point);
        gte_rtps();
        angle += 4;
        gte_stsxy(&screenPoints[1]);
        CopyScreenPoint(&screenPoints[0], &screenPoints[1]); /* frame interpolation */
        PRIM_VERTEX_COLOR(&packet->gouraudTriangle, 2) = 0;
        CopyScreenPoint(&PRIM_XY(&packet->gouraudTriangle, 2), &screenPoints[1]); /* frame interpolation */
        gte_avsz4();
        gte_stszotz(&otz);
        slot = &g_orderingTable[otz];
        packet->gouraudTriangle.tag = *slot | 0x6000000;
        *slot = PACKET_ADDRESS(packet);
        packet++;
    } while (segmentsLeft != 0);
    g_nextPacket = (uint32_t *)packet;
}

/* 0x800EF164 */
void MakeGrayLevelColors(uint32_t *colors, unsigned level)
{
    unsigned scaled;
    unsigned value;
    colors[0] = level << 5;
    scaled = colors[0] * 255;
    value = scaled >> 8;
    colors[1] = value | (value << 8) | (value << 16);
    value = scaled >> 8;
    colors[0] = (scaled >> 9) | ((value & 0xfe) << 7) | (value << 16);
}

/* 0x801018B4 */
void MakeFadeLevelColorPair(uint32_t *colors, unsigned level)
{
    unsigned value, scaled;
    if (level > 7)
        scaled = 224;
    else
        scaled = level << 5;
    scaled *= 255;
    value = scaled >> 8;
    colors[0] = (scaled >> 9) | ((value & 0xfe) << 7) | (value << 16);
    --level;
    if (level > 7)
        scaled = 224;
    else
        scaled = level << 5;
    scaled *= 255;
    value = scaled >> 8;
    colors[1] = (scaled >> 9) | ((value & 0xfe) << 7) | (value << 16);
}

extern SmallEntityFunc g_grayParticleBurstStates[];
extern SmallEntityFunc g_whiteFlashStates[];

/* 0x80100534 */
void UpdateGrayParticleBurst(SmallEntity *self)
{
    g_grayParticleBurstStates[self->state](self);
}

/* 0x800EE430 */
void UpdateWhiteFlash(SmallEntity *self)
{
    g_whiteFlashStates[self->state](self);
}
