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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_gemeinschaft_energy_ball_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftEnergyBallStates, sizeof(g_gemeinschaftEnergyBallStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftEnergyBallStates, sizeof(g_gemeinschaftEnergyBallStates)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftEnergyBallStates, sizeof(g_gemeinschaftEnergyBallStates)},
    {0},
};
