#include "handler_tables.h"
#include "sera_particle_work.h"
#include "state_tables.h"

struct SeraParticleWork;
void SeraShotChargeGlow_InitGlowParticles(Model *self, struct SeraParticleWork *data);
void SeraShotChargeGlow_UpdateGlow(Model *self, struct SeraParticleWork *data);
void SeraShotChargeGlow_FadeOut(Model *self, struct SeraParticleWork *data);

/* 0x800FB414 */
SeraParticleFunc g_seraShotChargeGlowStates[] = {
    SeraShotChargeGlow_InitGlowParticles,
    SeraShotChargeGlow_UpdateGlow,
    SeraShotChargeGlow_FadeOut,
};
