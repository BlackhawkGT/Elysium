#include "state_tables.h"

void GlydeBomb_BounceToRest(Model *self);
void GlydeBomb_RestAndStartFuse(Model *self);

/* 0x80104F84 in DAT/ST15T.BIN */
ModelFunc g_glydeBombDroppedSteps[] = {
    GlydeBomb_BounceToRest,
    GlydeBomb_RestAndStartFuse,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_glyde_bomb_6_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_glydeBombDroppedSteps, sizeof(g_glydeBombDroppedSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeBombDroppedSteps, sizeof(g_glydeBombDroppedSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeBombDroppedSteps, sizeof(g_glydeBombDroppedSteps)},
    {"DAT/ST18T.BIN", (void *)&g_glydeBombDroppedSteps, sizeof(g_glydeBombDroppedSteps)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeBombDroppedSteps, sizeof(g_glydeBombDroppedSteps)},
    {"DAT/ST30T.BIN", (void *)&g_glydeBombDroppedSteps, sizeof(g_glydeBombDroppedSteps)},
    {0},
};
