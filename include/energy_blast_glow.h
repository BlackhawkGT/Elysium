#ifndef MML2_ENERGY_BLAST_GLOW_H
#define MML2_ENERGY_BLAST_GLOW_H

#include "entity.h"
#include "rainbow_draw.h"

typedef struct EnergyBlastGlowData {
    EntityBody *owner;
} EnergyBlastGlowData;
#define ENERGY_BLAST_GLOW_DATA(e) ((EnergyBlastGlowData *)&(e)->data)

typedef void (*EnergyBlastGlowFunc)(Unit *self, EnergyBlastGlowData *data);

typedef struct EnergyBlastScreenPoints {
    RainbowPoint edges[2];
    RainbowPoint caps[2];
} EnergyBlastScreenPoints;

#endif
