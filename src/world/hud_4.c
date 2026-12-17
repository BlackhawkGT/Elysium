#include "frame_counter.h"
#include "collision_state.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gauge_updates.h"
#include "gauges.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"
#include "player_struct.h"
#include "player_functions.h"
#include "main_video_task.h"

/* 0x800DC09C */
GaugeFramePart g_gaugeFrameParts[27] = {
    { 0x64, 0, 0, 32, 0, 144, 32, 32 },   { 0x64, 0, 8, -9, 0, 128, 16, 16 },   { 0x64, 0, -4, 33, 56, 144, 24, 24 },
    { 0, 0, 4, 0, 80, 144, 16, 1 },       { 0x64, 0, -4, 24, 32, 144, 24, 24 }, { 0x64, 0, 0, 16, 120, 144, 16, 16 },
    { 0x64, 0, 0, 16, 120, 128, 16, 16 }, { 0x64, 0, -8, 24, 80, 168, 32, 24 }, { 0x64, 0, 0, 24, 96, 128, 24, 24 },
    { 0x64, 0, 4, 8, 104, 160, 16, 8 },   { 0, 0, 0, 0, 104, 152, 16, 1 },      { 0x64, 0, -4, 16, 80, 152, 24, 16 },
    { 0x64, 2, -16, 0, 32, 168, 16, 16 }, { 0, 2, 0, 0, 24, 176, 1, 16 },       { 0x64, 2, -16, 0, 0, 176, 16, 16 },
    { 0x64, 2, -16, 0, 48, 168, 16, 16 }, { 0, 2, 0, 0, 24, 176, 1, 16 },       { 0x64, 2, -16, 0, 0, 176, 16, 16 },
    { 0x64, 2, -16, 0, 64, 168, 16, 16 }, { 0, 2, 0, 0, 24, 176, 1, 16 },       { 0x64, 2, -16, 0, 0, 176, 16, 16 },
    { 0x64, 2, -16, 0, 32, 184, 16, 16 }, { 0, 2, 0, 0, 24, 176, 1, 16 },       { 0x64, 2, -16, 0, 0, 176, 16, 16 },
    { 0x64, 0, 0, 0, 0, 192, 8, 16 },     { 0, 0, 8, 0, 8, 192, 1, 16 },        { 0x64, 0, 0, 0, 24, 192, 8, 16 },
};

#define g_lifeGaugeAnimatedPartU (g_gaugeFrameParts[1].u)

typedef struct {
    uint32_t tag, color;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    uint32_t pad;
} TopGaugeQuad;
typedef TopGaugeQuad BottomGaugeQuad;

#define g_gauge1IconU (g_gaugeFrameParts[5].u)
#define g_gauge1IconV (g_gaugeFrameParts[5].v)
#define g_gauge1ButtonIconOffsetX (*(uint8_t *)&g_gaugeFrameParts[7].dx)
#define g_gauge1ButtonIconU (g_gaugeFrameParts[7].u)

/* 0x800BC814 */
void UpdateGauge1(Gauge *gauge)
{
    Player *player;
    GaugeFramePart *icon;
    GaugeFramePart *button;
    player = &g_player;
    SlideGauge(gauge);
    if (player->currentSpecialWeapon != 0) {
        if (gauge->slide == GAUGE_HIDDEN) {
            return;
        }
        gauge->slide = GAUGE_SLIDING_OUT;
    } else {
        if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0) {
            if (gauge->slide == GAUGE_HIDDEN) {
                gauge->slide = GAUGE_SLIDING_IN;
            }
        }
    }
    if (gauge->slide == GAUGE_HIDDEN) {
        return;
    }
    button = &g_gaugeFrameParts[7];
    icon = button - 2;
    if (player->carryFlags != 0 || player->action == PLAYER_ACTION_LIFT) {
        icon->u = 0x88;
        icon->v = 0x80;
        gauge->clut = 0x7fd0;
        button->u = 0x90;
        button->dx = -4;
        return;
    }
    icon->u = 0x78;
    icon->v = 0x90;
    gauge->clut = 0x7fd0;
    if (player->lockOnTarget != 0) {
        if ((g_frameCounter & 4) != 0) {
            icon->u = 0x88;
            icon->v = 0x80;
        }
        if ((((EntityBody *)player->lockOnTarget)->extraCollisionShapeCount & 2) == 0) {
            gauge->clut = 0x7fd2;
        }
    }
    button->u = 0x50;
    button->dx = -8;
    if ((player->buttonsHeld & (uint16_t)player->specialWeaponButton) != 0 && (g_frameCounter & 4) != 0) {
        button->u = 0x70;
    }
}

/* 0x800BD074 */
void DrawTopLifeGauge(Gauge *gauge)
{
    DrawBuffer *buffer;
    PacketCursor *cursor;
    uint32_t *head;
    TopGaugeQuad *pk;
    uint32_t rgb;
    short y;
    short x;
    uint16_t redPart;
    uint16_t greenPart;
    uint16_t bluePart;
    buffer = g_currentDrawBuffer;
    cursor = (PacketCursor *)&g_nextPacket;
    head = cursor->packet;
    pk = (TopGaugeQuad *)DrawGaugeFrame(gauge, head, (uint16_t)gauge->stackIndex * 17 + 18);
    x = gauge->x - (gauge->drainLength + 16);
    y = (uint16_t)gauge->stackIndex * 17 + 25;
    redPart = gauge->colorData.bytes.red;
    greenPart = gauge->colorData.bytes.green;
    bluePart = gauge->colorData.bytes.blue;
    rgb = (gauge->colorData.color & 0xffffff) >> 1;
    pk->tag = PACKET_TAG(pk + 1, 5);
    pk->color = rgb | 0x28000000;
    setXYWH(pk, x, y, gauge->drainLength, 3);
    pk++;
    if (gauge->lifeLength > 0) {
        x = gauge->x - (gauge->lifeLength + 16);
        pk->tag = PACKET_TAG(pk + 1, 5);
        rgb = (((bluePart * 9) / 10) << 16) | (((greenPart * 9) / 10) << 8) | ((redPart * 9) / 10);
        pk->color = rgb | 0x28000000;
        setXYWH(pk, x, y, gauge->lifeLength, 3);
        pk++;
        rgb = gauge->colorData.color & 0xffffff;
        pk->tag = buffer->orderingTable[2] | 0x05000000;
        pk->color = rgb | 0x28000000;
        setXYWH(pk, x, y + 1, gauge->lifeLength, 1);
        pk++;
    }
    pk[-1].tag = buffer->orderingTable[2] | 0x05000000;
    buffer->orderingTable[2] = PACKET_LINK(cursor->packet);
    cursor->packet = (uint32_t *)pk;
}

/* 0x800BD490 */
void DrawBottomLifeGauge(Gauge *gauge)
{
    DrawBuffer *buffer;
    PacketCursor *cursor;
    uint32_t *head;
    BottomGaugeQuad *pk;
    uint32_t rgb;
    short y;
    short x;
    uint16_t redPart;
    uint16_t greenPart;
    uint16_t bluePart;
    cursor = (PacketCursor *)&g_nextPacket;
    head = cursor->packet;
    buffer = g_currentDrawBuffer;
    pk = (BottomGaugeQuad *)DrawGaugeFrame(gauge, head, gauge->stackIndex * 16 + 208);
    x = gauge->x + 4;
    y = gauge->stackIndex * 16 + 214;
    redPart = gauge->colorData.bytes.red;
    greenPart = gauge->colorData.bytes.green;
    bluePart = gauge->colorData.bytes.blue;
    rgb = (gauge->colorData.color & 0xffffff) >> 1;
    pk->tag = PACKET_TAG(pk + 1, 5);
    pk->color = rgb | 0x28000000;
    setXYWH(pk, x, y, gauge->drainLength, 4);
    pk++;
    if (gauge->lifeLength > 0) {
        x = gauge->x + 4;
        pk->tag = PACKET_TAG(pk + 1, 5);
        rgb = (((bluePart * 9) / 10) << 16) | (((greenPart * 9) / 10) << 8) | ((redPart * 9) / 10);
        pk->color = rgb | 0x28000000;
        setXYWH(pk, x, y, gauge->lifeLength, 4);
        pk++;
        rgb = gauge->colorData.color & 0xffffff;
        pk->tag = buffer->orderingTable[2] | 0x05000000;
        pk->color = rgb | 0x28000000;
        setXYWH(pk, x, y + 1, gauge->lifeLength, 2);
        pk++;
    }
    pk[-1].tag = buffer->orderingTable[2] | 0x05000000;
    buffer->orderingTable[2] = PACKET_LINK(cursor->packet);
    cursor->packet = (uint32_t *)pk;
}

/* 0x800BCA28 */
void UpdateSpecialWeaponGauge(Gauge *gauge)
{
    Player *player;

    player = &g_player;
    SlideGauge(gauge);
    if (player->currentSpecialWeapon != 0) {
        if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0 &&
            gauge->slide == GAUGE_HIDDEN) {
            gauge->slide = GAUGE_SLIDING_IN;
        }
    } else if (gauge->slide != GAUGE_HIDDEN) {
        gauge->slide = GAUGE_SLIDING_OUT;
    }
}

#define LIME_LIFE_GAUGE_COLOR 0x63FFDE

/* 0x800BBCE4 */
void ShowPurpleTopLifeGauge(EntityBody *owner, char style, uint8_t shift)
{
    ShowTopLifeGauge(owner, style, shift, 0xff63de);
}

/* 0x800BBED0 */
void ShowLimeBottomLifeGauge(uint8_t *owner, char style, uint8_t shift)
{
    ShowBottomLifeGauge((struct EntityBody *)owner, style, shift, LIME_LIFE_GAUGE_COLOR);
}

/* 0x800BCEA8 */
void UpdateTopLifeGauge(Gauge *gauge)
{
    uint16_t drainDelay;
    if (gauge->owner != 0 && (signed char)gauge->owner->flags == 0) {
        gauge->owner = 0;
    }
    if (gauge->owner == 0) {
        if (gauge->slide != GAUGE_HIDDEN) {
            gauge->slide = GAUGE_SLIDING_OUT;
        } else {
            gauge->flags = 0;
        }
    } else if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0 &&
               gauge->slide == GAUGE_HIDDEN) {
        gauge->slide = GAUGE_SLIDING_IN;
    }
    SlideGauge(gauge);
    gauge->lifeLength = 0;
    if (gauge->owner != 0) {
        if (gauge->owner->life >= 0) {
            gauge->lifeLength = gauge->owner->life >> gauge->colorData.bytes.lifeShift;
        }
        if (gauge->drainDelay == 0 && gauge->lastLife != gauge->owner->life) {
            gauge->drainDelay = 1;
        }
        gauge->lastLife = gauge->owner->life;
    } else {
        if (gauge->lastLife >= 0) {
            gauge->lifeLength = gauge->lastLife >> gauge->colorData.bytes.lifeShift;
        }
        if (gauge->drainDelay == 0) {
            gauge->drainDelay = 1;
        }
    }
    if (gauge->drainDelay != 0) {
        if (gauge->drainLength > gauge->lifeLength) {
            drainDelay = gauge->drainDelay + 1;
            gauge->drainDelay = drainDelay;
            if ((g_frameCounter & 1) != 0 && drainDelay > 8) {
                gauge->drainLength--;
                return;
            }
        } else {
            gauge->drainLength = gauge->lifeLength;
            gauge->drainDelay = 0;
        }
    }
}

/* 0x800BD2C4 */
void UpdateBottomLifeGauge(Gauge *gauge)
{
    uint16_t drainDelay;
    if (gauge->owner != 0 && (signed char)gauge->owner->flags == 0) {
        gauge->owner = 0;
    }
    if (gauge->owner == 0) {
        if (gauge->slide != GAUGE_HIDDEN) {
            gauge->slide = GAUGE_SLIDING_OUT;
        } else {
            gauge->flags = 0;
        }
    } else if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0 &&
               gauge->slide == GAUGE_HIDDEN) {
        gauge->slide = GAUGE_SLIDING_IN;
    }
    SlideGauge(gauge);
    gauge->lifeLength = 0;
    if (gauge->owner != 0) {
        if (gauge->owner->life >= 0) {
            gauge->lifeLength = gauge->owner->life >> gauge->colorData.bytes.lifeShift;
        }
        if (gauge->drainDelay == 0 && gauge->lastLife != gauge->owner->life) {
            gauge->drainDelay = 1;
        }
        gauge->lastLife = gauge->owner->life;
    } else {
        if (gauge->lastLife >= 0) {
            gauge->lifeLength = gauge->lastLife >> gauge->colorData.bytes.lifeShift;
        }
        if (gauge->drainDelay == 0) {
            gauge->drainDelay = 1;
        }
    }
    if (gauge->drainDelay != 0) {
        if (gauge->drainLength > gauge->lifeLength) {
            drainDelay = gauge->drainDelay + 1;
            gauge->drainDelay = drainDelay;
            if ((g_frameCounter & 1) != 0 && drainDelay > 8) {
                gauge->drainLength--;
                return;
            }
        } else {
            gauge->drainLength = gauge->lifeLength;
            gauge->drainDelay = 0;
        }
    }
}

/* 0x800BC29C */
void UpdateLifeGauge(Gauge *gauge)
{
    /* The frame counter uses only the low halfword; the upper half stays unchanged. */
    GaugeFramePart *part = &g_gaugeFrameParts[1];
    HudState *hud = &g_hudState;
    Player *player = &g_player;
    GameplayState *state;
    uint16_t drainDelay;
    if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0 &&
        gauge->slide == GAUGE_HIDDEN) {
        gauge->slide = GAUGE_SLIDING_IN;
    }
    SlideGauge(gauge);
    state = &g_gameplayState;
    if (state->dangerWarning.signedValue > 0) {
        hud->lifeGaugeFrameData.halves.frame = (short)((hud->lifeGaugeFrameData.halves.frame + 1) % 6);
        if (state->dangerWarning.signedValue == 2) {
            state->dangerWarning.value++;
            gauge->clut = 0x7fd2;
        }
    } else {
        if ((g_frameCounter & 3) == 0) {
            hud->lifeGaugeFrameData.halves.frame = (short)((hud->lifeGaugeFrameData.halves.frame + 1) % 6);
        }
        gauge->clut = 0x7fd0;
    }
    part->u = hud->lifeGaugeFrameData.halves.frame << 4;
    gauge->maxLength = (short)((int16_t)player->maxLife * 5 >> 4) - 1;
    gauge->lifeLength = (uint16_t)((player->life * 5 + 15) >> 4);
    if (gauge->maxLength <= gauge->lifeLength) {
        if ((int16_t)player->maxLife == player->life) {
            gauge->lifeLength = gauge->maxLength;
        } else {
            gauge->lifeLength = gauge->maxLength - 1;
        }
    }
    if (gauge->lastLife == player->life) {
        if (gauge->drainDelay == 0) {
            gauge->drainDelay = 1;
        }
    } else {
        gauge->lastLife = player->life;
        if (player->life == 0) {
            gauge->drainDelay = 24;
        } else {
            gauge->drainDelay = 0;
        }
    }
    if (gauge->drainDelay != 0) {
        if (gauge->drainLength > gauge->lifeLength) {
            drainDelay = gauge->drainDelay + 1;
            gauge->drainDelay = drainDelay;
            if ((g_frameCounter & 1) != 0 && drainDelay > 24) {
                gauge->drainLength--;
                return;
            }
        } else {
            gauge->drainLength = gauge->lifeLength;
            gauge->drainDelay = 0;
        }
    }
}

/* 0x800BCAC8 */
void DrawSpecialWeaponGauge(Gauge *gauge)
{
    Player *player = &g_player;
    uint32_t *ot;
    PacketCursor *cursor;
    TopGaugeQuad *quad;
    short partial;
    short wholeShot;
    short x;
    short y;
    int computedHeight;
    ot = &g_currentDrawBuffer->orderingTable[2];
    quad = (TopGaugeQuad *)DrawGaugeFrame(gauge, g_nextPacket, 228);
    y = 201;
    partial = player->specialWeaponEnergy % player->specialWeaponShotCost;
    wholeShot = player->specialWeaponEnergy - partial;
    x = gauge->x + 6;
    if (player->specialWeaponEnergy == player->specialWeaponMaxEnergy) {
        if (player->specialWeaponEnergy < player->specialWeaponShotCost) {
            partial = 64;
            wholeShot = 0;
        } else {
            partial = 0;
            wholeShot = 64;
        }
    } else {
        computedHeight = (partial << 6) + (player->specialWeaponMaxEnergy >> 1);
        computedHeight /= player->specialWeaponMaxEnergy;
        if (computedHeight == 0 && partial > 0) {
            partial = 1;
        } else {
            partial = computedHeight;
        }
        computedHeight = (wholeShot << 6) + (player->specialWeaponMaxEnergy >> 1);
        wholeShot = computedHeight / player->specialWeaponMaxEnergy;
    }
    if (wholeShot != 0) {
        y -= wholeShot;
        quad->tag = PACKET_TAG(quad + 1, 5);
        quad->color = 0x28008000;
        setXY4(quad, x, y, x + 4, y, x, y + wholeShot, x + 4, wholeShot + y);
        quad++;
        quad->tag = PACKET_TAG(quad + 1, 5);
        quad->color = 0x2830f020;
        setXYWH(quad, x, y, 3, wholeShot);
        quad++;
    }
    if (partial != 0) {
        y -= partial;
        quad->tag = PACKET_TAG(quad + 1, 5);
        quad->color = 0x28003000;
        setXYWH(quad, x, y, 4, partial);
        quad++;
        quad->color = 0x2810b010;
        quad->tag = PACKET_TAG(quad + 1, 5);
        setXYWH(quad, x, y, 3, partial);
        quad++;
    }
    if (player->specialWeaponMaxReserve != 0) {
        computedHeight = player->specialWeaponReserve * 64 + (player->specialWeaponMaxReserve - 1);
        computedHeight /= player->specialWeaponMaxReserve;
    } else {
        computedHeight = 64;
    }
    x = gauge->x + 12;
    y = 201 - computedHeight;
    quad->tag = PACKET_TAG(quad + 1, 5);
    quad->color = 0x28c03010;
    setXYWH(quad, x, y, 6, computedHeight);
    quad++;
    quad->tag = *ot | 0x05000000;
    quad->color = 0x28f08040;
    setXYWH(quad, x + 1, y, 4, computedHeight);
    cursor = (PacketCursor *)&g_nextPacket;
    *ot = PACKET_LINK(cursor->packet);
    quad++;
    cursor->packet = (uint32_t *)quad;
}
