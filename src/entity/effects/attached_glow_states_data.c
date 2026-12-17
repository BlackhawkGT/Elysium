#include "attached_glow_states.h"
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_attached_glow_states_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST12T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST13T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST14T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST16T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST1703T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST17T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST1902T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST19T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST21T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST26T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST28T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST2FT.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST3302T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST33T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST36T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST38T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST40T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST41T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST42T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST43T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST48T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST4DT.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST4ET.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST4FT.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST50T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST51T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {"DAT/ST55T.BIN", (void *)&g_attachedGlowVariants, sizeof(g_attachedGlowVariants)},
    {0},
};
