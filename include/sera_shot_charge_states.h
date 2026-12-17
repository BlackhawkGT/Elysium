#ifndef MML2_SERA_SHOT_CHARGE_STATES_H
#define MML2_SERA_SHOT_CHARGE_STATES_H

#include "entity.h"
#include "sera_particle_work.h"
#include "struct_copies.h"

void DrawSeraShotChargeGlow(Model *self, SeraParticleWork *data);
void DrawPartsMidpointGlow(Model *self, SeraParticleWork *data);
void DrawPartsMidpointGlowPolys(Model *self, SeraParticleWork *data);
PaddedShortVector GetExtendedPartsMidpoint(void *model, SeraParticleWork *data);

#endif
