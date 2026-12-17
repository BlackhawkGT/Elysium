#include "gauges.h"
#include "world_functions.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800DC094 */
uint16_t g_gaugeFrameCluts[4] = {
    0x7FD0,
    0x7FD2,
    0x7FD3,
    0,
};

/* 0x800BBD10 */
void ShowTopLifeGauge(EntityBody *owner, char type, uint8_t shift, uint32_t color)
{
    Gauge *gauge;
    int i;
    int remaining;
    int frameStyle;
    int count;
    count = 0;
    if (g_gameMode == 2)
        return;
    gauge = g_lifeGauges;
    i = 2;
    do {
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->owner == owner)
            return;
        gauge++;
        remaining = i;
        i--;
    } while (remaining != 0);
    gauge = g_lifeGauges;
    i = 2;
    do {
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->kind == 3)
            count++;
        gauge++;
        remaining = i;
        i--;
    } while (remaining != 0);
    gauge = g_lifeGauges;
    for (i = 0; i < 3; gauge++, i++) {
        if (GAUGE_DATA(gauge)->signedFlags.flags == 0) {
            gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
            gauge->stackIndex = count;
            gauge->kind = 3;
            gauge->frameStyle = type + 3;
            gauge->colorData.bytes.red = (uint8_t)color & 0xfe;
            gauge->colorData.bytes.green = (uint8_t)(color >> 8) & 0xfe;
            gauge->colorData.bytes.blue = (uint8_t)(color >> 16) & 0xfe;
            gauge->colorData.bytes.lifeShift = shift;
            gauge->drainDelay = 0;
            gauge->maxLength = (short)owner->maxLife >> shift;
            gauge->drainLength = owner->life >> shift;
            gauge->owner = owner;
            gauge->x = gauge->maxLength + 336;
            frameStyle = g_topGaugeFrameStyle;
            gauge->clut = g_gaugeFrameCluts[frameStyle];
            gauge->lastLife = owner->life;
            return;
        }
    }
}
