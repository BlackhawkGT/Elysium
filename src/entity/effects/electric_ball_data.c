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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_electric_ball_data[] = {
    {"DAT/ST38T.BIN", (void *)&g_electricBallStates, sizeof(g_electricBallStates)},
    {"DAT/ST5CT.BIN", (void *)&g_electricBallVariant1States, sizeof(g_electricBallVariant1States)},
    {0},
};
