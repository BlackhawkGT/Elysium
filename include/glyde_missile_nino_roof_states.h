#ifndef MML2_GLYDE_MISSILE_NINO_ROOF_STATES_H
#define MML2_GLYDE_MISSILE_NINO_ROOF_STATES_H

#include "entity_pool_updates.h"

extern ModelFunc g_glydeMissileNinoRoofStates[4];
void UpdateGlydeMissile_NinoRoof(Model *self);

void GlydeMissile_NinoRoof_FlyAtTarget(Model *self);
void GlydeMissile_NinoRoof_CarriedThenThrown(Model *self);

#endif
