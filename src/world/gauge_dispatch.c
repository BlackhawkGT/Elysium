#include "gauges.h"
#include "scalar_types.h"
#include "state_tables.h"

extern void (*GaugeUpdaters[])(Gauge *);

/* 0x800BC174 */
void UpdateGauges(void)
{
    Gauge *gauge = g_gauges;
    unsigned int i = GAUGE_COUNT - 1;

    do {
        if (gauge->flags & GAUGE_UPDATE) {
            GaugeUpdaters[gauge->kind](gauge);
        }
        ++gauge;
    } while (i-- > 0);
}

extern void (*GaugeDrawers[])(Gauge *gauge);

/* 0x800BC1F8 */
void DrawGauges(void)
{
    Gauge *gauge = g_gauges;
    unsigned int i = GAUGE_COUNT - 1;

    do {
        if ((gauge->flags & GAUGE_DRAW) && gauge->slide != GAUGE_HIDDEN) {
            BeginGaugeSide(gauge); /* widescreen */
            if (!DrawGaugeUI(gauge, gauge - g_gauges)) { /* native UI */
            GaugeDrawers[gauge->kind](gauge);
            } /* end of native UI */
            EndScreenSide(); /* widescreen */
        }
        if (!((gauge->flags & GAUGE_DRAW) && gauge->slide != 0)) { /* native UI */
            DrawLeavingGaugeUI(gauge - g_gauges);
        } /* end of native UI */
        ++gauge;
    } while (i-- > 0);
}
