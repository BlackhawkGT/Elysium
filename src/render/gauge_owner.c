#include "gauges.h"

/* 0x800BBE84 */
void HideFirstLifeGaugeForOwner(struct EntityBody *owner)
{
    Gauge *gauge = g_lifeGauges;
    int i;

    /* Checks the first life gauge three times; the loop never moves on to the others. */
    for (i = 0; i < 3; i++) {
        if (GAUGE_DATA(gauge)->signedFlags.flags && gauge->owner == owner) {
            gauge->flags = 0;
            return;
        }
    }
}
