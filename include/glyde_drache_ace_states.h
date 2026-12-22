#ifndef MML2_GLYDE_DRACHE_ACE_STATES_H
#define MML2_GLYDE_DRACHE_ACE_STATES_H
#include "glyde_drache_nino_states.h"
extern ModelFunc g_glydeDracheAceVariant3Steps[7];
extern ModelFunc g_glydeDracheAceStates[];
void GlydeDracheAce_Variant3_DefeatSequence(struct Model *self);
uint32_t GlydeDracheAce_TestMapCollision(struct Model *self);
void GlydeDracheAce_Variant3_Fight(struct Model *self);
#endif
