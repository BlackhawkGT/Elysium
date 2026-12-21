#include "effect_functions.h"
#include "gemeinschaft_energy_ball_init.h"
#include "gemeinschaft_energy_ball_states.h"
#include "state_tables.h"

void GemeinschaftEnergyBall_Init(Model *self);
void GemeinschaftEnergyBall_DrawRingThenRemove(Model *self);

/* 0x800FDA8C in DAT/ST0E01T.BIN */
ModelFunc g_gemeinschaftEnergyBallStates[] = {
    GemeinschaftEnergyBall_Init,
    GemeinschaftEnergyBall_FadeInAndShootAtPlayer,
    GemeinschaftEnergyBall_DrawRingThenRemove,
};
