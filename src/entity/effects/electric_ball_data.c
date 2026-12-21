#include "electric_ball_states.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "effect_functions.h"
#include "entity_callback_tables.h"

void ElectricBall_InitGlow(Model *self, struct SeraParticleWork *data);
void ElectricBall_GlowThenArc(Model *self, struct SeraParticleWork *data);
void ElectricBall_DrawArcs(Model *self, struct SeraParticleWork *data);

/* 0x80101238 */
SeraParticleFunc g_electricBallVariant1States[] = {
    ElectricBall_InitGlow,
    ElectricBall_GlowThenArc,
    ElectricBall_DrawArcs,
};

void ElectricBall_Discharge(Model *self);

/* 0x800FE3C4 */
ModelFunc g_electricBallStates[] = {
    ElectricBall_Init,
    ElectricBall_Charge,
    ElectricBall_Discharge,
    ElectricBall_Burst,
};
