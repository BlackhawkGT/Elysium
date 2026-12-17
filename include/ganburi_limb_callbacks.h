#ifndef MML2_GANBURI_LIMB_CALLBACKS_H
#define MML2_GANBURI_LIMB_CALLBACKS_H

#include "entity_pool_updates.h"
#include "models_props.h"

extern ModelFunc g_ganburiLimbStates[4];
void GanburiLimb_AnimateEffect(Model *self, GanburiLimbData *glow);
void SetGanburiLimbHitSphere(Model *limb);

#endif
