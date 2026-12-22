#include "drill_bon_bomb_tether.h"
#include "state_tables.h"

void GemeinschaftGlydeCarGlow_CalincaTundraB_InitFlash(Unit *unit);
void GemeinschaftGlydeCarGlow_CalincaTundraB_GrowPulseAndShrinkFlash(Unit *self);

/* 0x800FDB90 in DAT/ST0E01T.BIN */
UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates[] = {
    GemeinschaftGlydeCarGlow_CalincaTundraB_InitFlash,
    GemeinschaftGlydeCarGlow_CalincaTundraB_GrowPulseAndShrinkFlash,
    DespawnUnit,
};
