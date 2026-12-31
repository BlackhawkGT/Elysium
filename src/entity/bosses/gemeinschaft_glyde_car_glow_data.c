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

void GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow(Unit *state);
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash(Unit *state);
void GemeinschaftGlydeCarGlow_CalincaTundraB_InitSteadyGlow(Unit *unit);
void GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow(Unit *self);

/* 0x800FDB7C in DAT/ST0E01T.BIN */
UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBVariants[] = {
    GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow,
    GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash,
};

/* 0x800FDB84 in DAT/ST0E01T.BIN */
UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[] = {
    GemeinschaftGlydeCarGlow_CalincaTundraB_InitSteadyGlow,
    GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow,
    DespawnUnit,
};
