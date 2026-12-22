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

/* 0x80100F50 */
uint8_t g_risingPuffStartTimers[4] = {
    0,
    11,
    18,
    7,
};

/* 0x80100F54 */
signed char g_risingPuffStartHeights[4] = {
    0,
    58,
    90,
    38,
};

/* 0x80100F58 */
uint8_t g_risingPuffStartFramesLeft[4] = {
    64,
    53,
    46,
    57,
};

/* 0x80100F5C */
uint8_t g_risingPuffTextureU[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};
