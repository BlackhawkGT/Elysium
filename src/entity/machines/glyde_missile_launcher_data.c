#include "state_tables.h"

void GlydeMissileLauncher_Init(Model *self);
void GlydeMissileLauncher_FireWaves(Model *self);

/* 0x80107BA0 in DAT/ST1802T.BIN */
ModelFunc g_glydeMissileLauncherStates[] = {
    GlydeMissileLauncher_Init,
    GlydeMissileLauncher_FireWaves,
};
