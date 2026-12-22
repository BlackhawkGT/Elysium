#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"

/* 0x800FB65C */
uint32_t g_particleQuadColors[8] = {
    0xFF, 0xFF00, 0xFF0000, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
};

void SeraTeleportFlash_MotherZoneD_Init(Unit *self, CounterUnitData *data);
void SeraTeleportFlash_MotherZoneD_DrawUntilDone(Unit *self, CounterUnitData *data);

/* 0x800FB67C */
CounterUnitFunc g_seraTeleportFlashMotherZoneDStates[] = {
    SeraTeleportFlash_MotherZoneD_Init,
    SeraTeleportFlash_MotherZoneD_DrawUntilDone,
};
