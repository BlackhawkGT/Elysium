#ifndef MML2_GEMEINSCHAFT_ENERGY_BALL_STATES_H
#define MML2_GEMEINSCHAFT_ENERGY_BALL_STATES_H

#include "effect_functions.h"
#include "entity.h"

extern ModelFunc g_gemeinschaftEnergyBallStates[3];
extern uint16_t g_gemeinschaftEnergyBallRingAngles[];
extern uint16_t g_gemeinschaftEnergyBallRingShifts[];
extern uint16_t g_gemeinschaftEnergyBallRingHeights[];

void GemeinschaftEnergyBall_DrawSpriteRing(Model *self);

#endif
