#include "angles.h"
#include "draw_env.h"
#include "entity.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "packet_tags.h"
#include "random.h"
#include "ripple_spark_drawing.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sine_cosine_table.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "units.h"
#include <INLINE_C.H>

/* 0x800F84EC */
void RippleWeaponEffect_DrawShockwaveRipple(Unit *self)
{
    int textureShift;
    int textureShiftY;
    int centerY;
    int centerX;
    int outerRadius;
    int angle;
    int innerRadius;
    uint32_t *ot;
    ScreenPoint segmentCorners[4];
    ScreenPoint clampedCorners[4];
    POLY_FT4 *packet;
    uint32_t corner;
    CounterUnitData *data;

    textureShift = 0;
    /* Always 0; it is added to two of the v coordinates. */
    textureShiftY = 0;
    data = COUNTER_UNIT_DATA(self);
    if (self->state == 0) {
        data->timer = 0;
        data->valueData.value = self->spawn.settings.spawnSetting << 8;
        self->state++;
    }
    if (g_screenWipeActive != 0) {
        return;
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    centerX = self->position.x;
    centerY = self->position.y;
    outerRadius = (short)data->timer + ((short)data->valueData.value >> 8);
    innerRadius = (short)data->timer;
    BeginFIRipple(self, innerRadius, outerRadius); /* frame interpolation */
    packet = (POLY_FT4 *)g_nextPacket;
    segmentCorners[0].x = centerX + (g_sinCosPairs[0][1] * outerRadius >> 12);
    segmentCorners[0].y = centerY + (g_sinCosPairs[0][0] * outerRadius >> 12);
    segmentCorners[1].x = centerX + (g_sinCosPairs[0][1] * innerRadius >> 12);
    segmentCorners[1].y = centerY + (g_sinCosPairs[0][0] * innerRadius >> 12);
    angle = 128;
    do {
        segmentCorners[2].x = centerX + (g_sinCosPairs[angle & ANGLE_MASK][1] * outerRadius >> 12);
        segmentCorners[2].y = centerY + (g_sinCosPairs[angle & ANGLE_MASK][0] * outerRadius >> 12);
        segmentCorners[3].x = centerX + (g_sinCosPairs[angle & ANGLE_MASK][1] * innerRadius >> 12);
        segmentCorners[3].y = centerY + (g_sinCosPairs[angle & ANGLE_MASK][0] * innerRadius >> 12);
        switch ((angle & 0xf00) >> 10) {
            case 0:
                textureShift = -(signed char)self->spawn.settings.spawnSetting3;
                break;
            case 1:
                textureShift = (signed char)self->spawn.settings.spawnSetting3;
                break;
            case 2:
                textureShift = (signed char)self->spawn.settings.spawnSetting3;
                break;
            case 3:
                textureShift = -(signed char)self->spawn.settings.spawnSetting3;
                break;
        }
        clampedCorners[0] = segmentCorners[0];
        clampedCorners[1] = segmentCorners[1];
        clampedCorners[2] = segmentCorners[2];
        clampedCorners[3] = segmentCorners[3];
        corner = 3;
        if (FixingOriginalBugs()) corner = 4; /* bug fix */
        while (corner-- > 0) {
            if (clampedCorners[corner].x < 0) {
                clampedCorners[corner].x = 0;
            }
            if (clampedCorners[corner].x > 320) {
                clampedCorners[corner].x = 320;
            }
            clampedCorners[corner].x = CUT_AT_WIDE_SIDES(segmentCorners[corner].x); /* widescreen */
            if (clampedCorners[corner].y < 0) {
                clampedCorners[corner].y = 0;
            }
            if (clampedCorners[corner].y > 240) {
                clampedCorners[corner].y = 240;
            }
        }
        packet->tag = 0x9000000;
        PRIM_RGBC(packet) = 0x2c808080;
        if (clampedCorners[3].x < 128) {
            packet->tpage = getTPage(2, 0, 0, g_currentDrawBuffer->draw.clip.y);
        } else {
            packet->tpage = getTPage(2, 0, 64, g_currentDrawBuffer->draw.clip.y);
            textureShift -= 64;
        }
        packet->x0 = clampedCorners[3].x;
        packet->y0 = clampedCorners[3].y;
        packet->x1 = clampedCorners[1].x;
        packet->y1 = clampedCorners[1].y;
        packet->x2 = clampedCorners[2].x;
        packet->y2 = clampedCorners[2].y;
        packet->x3 = clampedCorners[0].x;
        packet->y3 = clampedCorners[0].y;
        packet->u0 = clampedCorners[3].x + textureShift;
        packet->v0 = clampedCorners[3].y + textureShiftY;
        packet->u1 = clampedCorners[1].x + textureShift;
        packet->v1 = clampedCorners[1].y + textureShiftY;
        packet->u2 = clampedCorners[2].x + textureShift;
        packet->v2 = clampedCorners[2].y;
        packet->u3 = clampedCorners[0].x + textureShift;
        packet->v3 = clampedCorners[0].y;
        addPrims(ot, packet, packet);
        angle += 128;
        packet++;
        segmentCorners[0] = segmentCorners[2];
        segmentCorners[1] = segmentCorners[3];
    } while (angle <= ANGLE_360);
    g_nextPacket = (uint32_t *)packet;
    EndFIRipple(); /* frame interpolation */
    data->valueData.value += 0x40;
    data->timer += (signed char)self->spawn.settings.spawnSetting2;
    if (((short)data->timer) > WideRippleReach(self->extra.size, centerX, centerY)) { /* widescreen */
        RemoveUnit(self);
    }
}

/* 0x800F89F8 */
void RippleWeaponEffect_DrawPulsingGlow(Unit *self)
{
    CounterUnitData *data = COUNTER_UNIT_DATA(self);
    SpritePacket *sprite;
    SpritePacket *outerSprite;
    int size;
    if (self->state == 0) {
        data->timer = 0;
        data->valueData.value = 0;
        self->state++;
    }
    switch (self->phase) {
        case 0:
            (*(int16_t *)&data->timer)++;
            if ((*(int16_t *)&data->timer) > 96) {
                data->timer = 96;
                self->phase++;
            }
            break;
        case 1:
            data->timer = 96 - (rcossin_tbl[(data->angle & ANGLE_MASK) * 2] >> 10);
            data->angle = (data->angle + ANGLE_45) & 0x3ff;
            break;
    }
    sprite = (SpritePacket *)g_nextEffectPacket;
    size = *(int16_t *)&data->timer;
    sprite->code = 0xf0000000;
    sprite->clut = 0x2280f000;
    sprite->xy0 = ((uint32_t)(uint16_t)self->position.y << 16) | (self->position.x & 0xffff);
    sprite->xy1 = (self->position.z & 0xffff) | 0x10000;
    sprite->wh = size;
    sprite->tag = 0x4000;
    sprite++;
    outerSprite = sprite;
    outerSprite->code = 0xf0204000;
    outerSprite->clut = 0x22204000;
    outerSprite->xy0 = ((uint32_t)(uint16_t)self->position.y << 16) | (self->position.x & 0xffff);
    outerSprite->xy1 = (self->position.z & 0xffff) | 0x10000;
    outerSprite->wh = ((uint32_t)(size + 16) << 16) | (16 + size);
    outerSprite->tag = 0x4000;
    sprite++;
    g_nextEffectPacket = (uint32_t *)sprite;
}

/* 0x800F8B70 */
void RippleWeaponEffect_DrawSparkBurst(Unit *self)
{
    uint32_t i;
    uint32_t matrix[8];
    int viewPosition[4];
    SVECTOR points[4];
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *nextPacket;
    int shift;
    int radius;
    int innerRadius;
    int outerRadius;
    uint32_t angle;
    uint32_t leftAngle;
    uint32_t rightAngle;
    int depth;
    uint32_t *nextPair;
    uint32_t *orderingTableLink;
    uint8_t *rays;

    rays = (uint8_t *)&self->data;
    if (self->state == 0) {
        for (i = 0; i < 8; i++) {
            *(rays + i + 8) = (uint8_t)NEXT_RANDOM2() & 0x3f;
            *(rays + i) = (uint8_t)NEXT_RANDOM2() & 0x3f;
        }
        self->spawn.settings.spawnSetting4 = 9;
        self->state++;
    }
    if (--(*(signed char *)&self->spawn.settings.spawnSetting4) == 0) {
        RemoveUnit(self);
        return;
    }
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    SetRotMatrix(&g_viewMatrix);
    SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&self->position);
    gte_rt();
    gte_stlvnl(viewPosition);
    if (viewPosition[2] > (int)(g_pointDrawDistance * 4) || viewPosition[2] < 48)
        return;
    shift = 12 - g_mapScaleShift;
    firstPacket = packet = g_nextPacket;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    SetRotMatrix((MATRIX *)matrix);
    SetTransMatrix((MATRIX *)matrix);
    packet[2] = 0;
    nextPacket = packet + 3;
    packet[1] = 0xe1000220;
    packet[0] = PACKET_TAG(nextPacket, 2);
    packet = nextPacket;
    points[0].z = points[1].z = points[2].z = (short)viewPosition[2];
    for (i = 0; i < 8; i++, packet = nextPair) {
        angle = rays[i] << 6;
        leftAngle = (angle - 16) & ANGLE_MASK;
        rightAngle = (angle + 16) & ANGLE_MASK;
        radius = rays[i + 8] * (signed char)self->spawn.settings.spawnSetting4;
        innerRadius = radius - (radius >> 2);
        outerRadius = radius + (radius >> 2);
        points[2].x = (short)((radius * TC(angle)) >> shift) + viewPosition[0];
        points[2].y = (short)((radius * TS(angle)) >> shift) + viewPosition[1];
        points[0].x = (short)((radius * TC(leftAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(leftAngle)) >> shift) + viewPosition[1];
        points[1].x = (short)((innerRadius * TC(angle)) >> shift) + viewPosition[0];
        points[1].y = (short)((innerRadius * TS(angle)) >> shift) + viewPosition[1];
        gte_ldv3c(points);
        packet[1] = packet[7] = 0x3a000000;
        gte_rtpt_b();
        packet[3] = 0xc1808;
        packet[5] = 0x404040;
        gte_stsxy3_g3((struct POLY_G3 *)packet);
        points[0].x = (short)((radius * TC(rightAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(rightAngle)) >> shift) + viewPosition[1];
        gte_ldv0(points);
        gte_rtps();
        packet[0] = PACKET_TAG(packet + 9, 8);
        gte_stsxy((unsigned short *)(packet + 8));
        points[0].x = (short)((radius * TC(leftAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(leftAngle)) >> shift) + viewPosition[1];
        points[1].x = (short)((outerRadius * TC(angle)) >> shift) + viewPosition[0];
        points[1].y = (short)((outerRadius * TS(angle)) >> shift) + viewPosition[1];
        gte_ldv3c(points);
        packet[10] = packet[0x10] = 0x3a000000;
        gte_rtpt_b();
        packet[0xc] = 0xc1808;
        packet[0xe] = 0x404040;
        gte_stsxy3_g3((struct POLY_G3 *)(packet + 9));
        points[0].x = (short)((radius * TC(rightAngle)) >> shift) + viewPosition[0];
        points[0].y = (short)((radius * TS(rightAngle)) >> shift) + viewPosition[1];
        gte_ldv0(points);
        gte_rtps();
        nextPair = packet + 0x12;
        packet[9] = PACKET_TAG(nextPair, 8);
        gte_stsxy((unsigned short *)(packet + 0x11));
    }
    depth = (viewPosition[2] - ((innerRadius > outerRadius ? innerRadius : outerRadius) >> 1)) >> 2;
    if (depth <= 0)
        depth = 1;
    orderingTableLink = &g_orderingTable[depth];
    packet[-9] = *orderingTableLink | 0x8000000;
    *orderingTableLink = PACKET_ADDRESS(firstPacket);
    g_nextPacket = packet;
}

extern UnitFunc g_rippleWeaponEffectVariants[];

/* 0x800F84B0 */
void UpdateRippleWeaponEffect(Unit *self)
{
    ENTITY_HANDLER(self, g_rippleWeaponEffectVariants, variant)(self);
}
