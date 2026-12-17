#include "entity_pool_updates.h"
#include "game_functions.h"
#include "glyde_bomb.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

void GlydeBomb_Init(Model *self);
void GlydeBomb_RunDroppedSteps(Model *self);

/* 0x80104F70 in DAT/ST15T.BIN */
ModelFunc g_glydeBombStates[] = {
    GlydeBomb_Init,    GlydeBomb_RunDroppedSteps, GlydeBomb_CarriedOrThrown, GlydeBomb_WaitForReleaseSignal,
    GlydeBomb_Explode,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_glyde_bomb_2_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_glydeBombStates, sizeof(g_glydeBombStates)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeBombStates, sizeof(g_glydeBombStates)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeBombStates, sizeof(g_glydeBombStates)},
    {"DAT/ST18T.BIN", (void *)&g_glydeBombStates, sizeof(g_glydeBombStates)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeBombStates, sizeof(g_glydeBombStates)},
    {"DAT/ST30T.BIN", (void *)&g_glydeBombStates, sizeof(g_glydeBombStates)},
    {0},
};
