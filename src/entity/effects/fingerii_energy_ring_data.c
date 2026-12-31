#include "scalar_types.h"
#include "state_tables.h"

void FingeriiEnergyRing_DrawKind0(Unit *self);
void FingeriiEnergyRing_DrawKind1(Unit *self);
void FingeriiEnergyRing_DrawKind2(Unit *self);
void FingeriiEnergyRing_DrawKind3(Unit *self);
void FingeriiEnergyRing_DrawKind4(Unit *self);
void FingeriiEnergyRing_DrawKind5(Unit *self);

/* 0x801012F4 in DAT/ST0FT.BIN */
UnitFunc g_fingeriiEnergyRingVariants[] = {
    FingeriiEnergyRing_DrawKind0, FingeriiEnergyRing_DrawKind1, FingeriiEnergyRing_DrawKind2,
    FingeriiEnergyRing_DrawKind3, FingeriiEnergyRing_DrawKind4, FingeriiEnergyRing_DrawKind5,
    FingeriiEnergyRing_DrawKind0, FingeriiEnergyRing_DrawKind0,
};
