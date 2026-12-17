#include "effect_functions.h"
#include "kickable_can_states.h"
#include "state_tables.h"

void KickableCan_Init(Model *self);
void KickableCan_BounceWhenKicked(Model *self);
void KickableCan_ShowLandingMessage(Model *self);

/* 0x800F2C58 */
ModelFunc g_kickableCanStates[] = {
    KickableCan_Init,
    KickableCan_BounceWhenKicked,
    KickableCan_ShowLandingMessage,
};
