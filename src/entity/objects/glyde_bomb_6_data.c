#include "state_tables.h"

void GlydeBomb_BounceToRest(Model *self);
void GlydeBomb_RestAndStartFuse(Model *self);

/* 0x80104F84 in DAT/ST15T.BIN */
ModelFunc g_glydeBombDroppedSteps[] = {
    GlydeBomb_BounceToRest,
    GlydeBomb_RestAndStartFuse,
};
