#include <INLINE_C.H>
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
#include "struct_copies.h"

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
