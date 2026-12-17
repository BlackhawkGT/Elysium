#include "glyde_drache_cruise_states.h"
#include "state_tables.h"

void GlydeDracheAce_DiveAtPlayer(Model *self);
void GlydeDracheAce_DoNothing(Model *self);
void GlydeDracheAce_DoNothing2(Model *self);
void GlydeDracheAce_DoNothing3(Model *self);

/* 0x801078F8 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheAceFightSteps[] = {
    GlydeDracheAce_StartCruise, GlydeDracheAce_Cruise,     GlydeDracheAce_DiveAtPlayer,
    GlydeDracheAce_DoNothing,   GlydeDracheAce_DoNothing2, GlydeDracheAce_DoNothing3,
};

/* 0x80107910 in DAT/ST1802T.BIN */
uint8_t g_unusedGlydeDracheAceWanderTimes[16] = {
    60, 30, 60, 30, 60, 30, 60, 75, 60, 30, 60, 30, 60, 30, 60, 75,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_ace_7_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheAceFightSteps, sizeof(g_glydeDracheAceFightSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_unusedGlydeDracheAceWanderTimes, sizeof(g_unusedGlydeDracheAceWanderTimes)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheAceFightSteps, sizeof(g_glydeDracheAceFightSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_unusedGlydeDracheAceWanderTimes, sizeof(g_unusedGlydeDracheAceWanderTimes)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheAceFightSteps, sizeof(g_glydeDracheAceFightSteps)},
    {"DAT/ST18T.BIN", (void *)&g_unusedGlydeDracheAceWanderTimes, sizeof(g_unusedGlydeDracheAceWanderTimes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceFightSteps, sizeof(g_glydeDracheAceFightSteps)},
    {"DAT/ST3001T.BIN", (void *)&g_unusedGlydeDracheAceWanderTimes, sizeof(g_unusedGlydeDracheAceWanderTimes)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceFightSteps, sizeof(g_glydeDracheAceFightSteps)},
    {"DAT/ST30T.BIN", (void *)&g_unusedGlydeDracheAceWanderTimes, sizeof(g_unusedGlydeDracheAceWanderTimes)},
    {0},
};
