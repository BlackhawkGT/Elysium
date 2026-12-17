#ifndef MML2_PLAYER_PITCH_H
#define MML2_PLAYER_PITCH_H

#include "scalar_types.h"

struct Player;

uint32_t PitchPlayerWithStick(struct Player *player, int acceleration, int maxSpeed);
uint32_t LimitAngleStepTo512(struct Player *player, uint32_t target, uint32_t current, int step);

#endif
