#include <INLINE_C.H>
#include "white_flash.h"
#include "effects_small.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gray_particle_colors.h"
#include "packet_tags.h"
#include "sky_effects.h"
#include "random.h"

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
