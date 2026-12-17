#include "game_functions.h"
#include "game_globals.h"
#include "gauges.h"

#define g_specialWeaponGaugeFrameColor (g_gaugeFrameParts[8].pad)

/* 0x800BC0B0 */
void ResetGauges(void)
{
    Gauge *gauge;

    /* The cleared range runs 0x29C bytes past the start of the gauges, into the data stored after them. */
    ClearGaugesAndTheDataAfter();
    gauge = &g_gauges[0];
    gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
    gauge->kind = 0;
    gauge->frameStyle = 0;
    gauge->owner = (EntityBody *)&g_player;
    gauge->x = -38;
    gauge = &g_gauges[1];
    gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
    gauge->kind = 1;
    gauge->frameStyle = 1;
    gauge->owner = (EntityBody *)&g_player;
    gauge->x = 314;
    gauge = &g_gauges[2];
    gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
    gauge->kind = 2;
    gauge->frameStyle = 2;
    gauge->maxLength = 62;
    gauge->owner = (EntityBody *)&g_player;
    gauge->x = 314;
    gauge->clut = *(g_gaugeFrameCluts + g_specialWeaponGaugeFrameColor);
}
