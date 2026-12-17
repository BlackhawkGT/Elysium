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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_fingerii_energy_ring_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST22T.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST2ET.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST41T.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST42T.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST4DT.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST4ET.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {"DAT/ST4FT.BIN", (void *)&g_fingeriiEnergyRingVariants, sizeof(g_fingeriiEnergyRingVariants)},
    {0},
};
