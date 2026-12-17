#ifndef MML2_SERA_MISSILE_GLOW_CALLBACKS_H
#define MML2_SERA_MISSILE_GLOW_CALLBACKS_H

#include "entity.h"
#include "sera_missile_glow_work.h"

void SeraMissileGlow_DrawParticles(Model *self, SeraMissileGlowWork *data);
void SeraMissileGlow_DrawRays(Model *self, SeraMissileGlowWork *data);
void SeraMissileGlow_UpdateGlow(Model *self, SeraMissileGlowWork *data);

#endif
