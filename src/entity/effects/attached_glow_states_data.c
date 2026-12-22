#include "attached_glow_states.h"
#include "drill_bon_bomb_tether.h"
#include "state_tables.h"

void AttachedGlow_FadeIn(Unit *unit);
void AttachedGlow_DrawTrail(Unit *self);
void AttachedGlow_FadeOut(Unit *self);

/* 0x801012E8 in DAT/ST0FT.BIN */
UnitFunc g_attachedGlowVariants[] = {
    AttachedGlow_FadeIn,
    AttachedGlow_DrawTrail,
    AttachedGlow_FadeOut,
};

void AttachedGlow_Init(Unit *unit);
void AttachedGlow_RunVariant(Unit *unit);

/* 0x801012DC in DAT/ST0FT.BIN */
UnitFunc g_attachedGlowStates[] = {
    AttachedGlow_Init,
    AttachedGlow_RunVariant,
    DespawnUnit,
};
