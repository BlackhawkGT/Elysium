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
