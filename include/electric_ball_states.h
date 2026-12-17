#ifndef MML2_ELECTRIC_BALL_STATES_H
#define MML2_ELECTRIC_BALL_STATES_H

#include "entity.h"
#include "handler_tables.h"
#include "sera_particle_work.h"

void ElectricBall_Init(Model *self);
void ElectricBall_Charge(Model *self);
void ElectricBall_Burst(Model *self);

typedef void (*ParticleAction2)(uint8_t *, uint8_t *);
extern SeraParticleFunc g_electricBallVariant1States[];
void DrawElectricBallLines(Model *model, SeraParticleWork *data);
void DrawElectricBallGlow(Model *self, SeraParticleWork *data);
void DrawElectricBallGlowPolys(Model *self, SeraParticleWork *data);

#endif
