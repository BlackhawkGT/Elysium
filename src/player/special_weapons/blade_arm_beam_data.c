#include "wrapped_unit_updates.h"

void BladeArmBeam_Init(Unit *unit);
void BladeArmBeam_DrawWhileFiring(Unit *self, void *data);

/* 0x8010B4B8 in COMMON/PL00R0A.BIN */
Handler g_bladeArmBeamStates[] = {
    BladeArmBeam_Init,
    BladeArmBeam_DrawWhileFiring,
};
