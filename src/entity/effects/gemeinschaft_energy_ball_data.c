#include "effect_functions.h"
#include "gemeinschaft_energy_ball_init.h"
#include "gemeinschaft_energy_ball_states.h"
#include "scalar_types.h"
#include "state_tables.h"

void GemeinschaftEnergyBall_Init(Model *self);
void GemeinschaftEnergyBall_DrawRingThenRemove(Model *self);

/* 0x800FDA8C in DAT/ST0E01T.BIN */
ModelFunc g_gemeinschaftEnergyBallStates[] = {
    GemeinschaftEnergyBall_Init,
    GemeinschaftEnergyBall_FadeInAndShootAtPlayer,
    GemeinschaftEnergyBall_DrawRingThenRemove,
};

/* 0x800FDAA4 */
uint16_t g_gemeinschaftEnergyBallRingAngles[16] = {
    0, 512, 1024, 1536, 2048, 2560, 3072, 3584, 256, 768, 1280, 1792, 2304, 2816, 3328, 3840,
};

/* 0x800FDAC4 */
uint16_t g_gemeinschaftEnergyBallRingShifts[64] = {
    3, 4, 5, 6, 3, 4, 5, 6, 3, 4, 5, 6, 3, 4, 5, 6, 4, 5, 6, 7,  4, 5, 6, 7,  4, 5, 6, 7,  4, 5, 6, 7,
    6, 7, 8, 9, 6, 7, 8, 9, 6, 7, 8, 9, 6, 7, 8, 9, 7, 8, 9, 10, 7, 8, 9, 10, 7, 8, 9, 10, 7, 8, 9, 10,
};

/* 0x800FDB44 */
uint16_t g_gemeinschaftEnergyBallRingHeights[16] = {
    0, -2, -5, -7, -1, -6, -1, -1, -3, -4, -1, -4, -3, -5, -9, -2,
};
