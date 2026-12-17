#ifndef MML2_SERA_BEAM_CHARGE_H
#define MML2_SERA_BEAM_CHARGE_H

#include "entity.h"
#include "sera_particle_work.h"

typedef union SeraBeamChargeModel {
    Model model;
    struct {
        uint8_t _00[offsetof(Model, rotation.pitch)];
        SeraParticleWork particles;
    } charge;
} SeraBeamChargeModel;

extern SeraParticleFunc g_seraBeamChargeStates[5];

void UpdateSeraBeamCharge(Model *self);
void SeraBeamCharge_Init(Model *self, SeraParticleWork *data);
void SeraBeamCharge_GatherSparks(Model *self, SeraParticleWork *data);
void SeraBeamCharge_GrowGlow(Model *self, SeraParticleWork *data);
void SeraBeamCharge_FlickerUntilFired(Model *self, SeraParticleWork *data);
void SeraBeamCharge_FadeOut(Model *self, SeraParticleWork *data);

#endif
