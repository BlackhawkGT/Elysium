#include "state_tables.h"

void GlydeMissileLauncher_Init(Model *self);
void GlydeMissileLauncher_FireWaves(Model *self);

/* 0x80107BA0 in DAT/ST1802T.BIN */
ModelFunc g_glydeMissileLauncherStates[] = {
    GlydeMissileLauncher_Init,
    GlydeMissileLauncher_FireWaves,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_missile_launcher_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_glydeMissileLauncherStates, sizeof(g_glydeMissileLauncherStates)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeMissileLauncherStates, sizeof(g_glydeMissileLauncherStates)},
    {"DAT/ST18T.BIN", (void *)&g_glydeMissileLauncherStates, sizeof(g_glydeMissileLauncherStates)},
    {0},
};
