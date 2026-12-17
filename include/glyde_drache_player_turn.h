#ifndef MML2_GLYDE_DRACHE_PLAYER_TURN_H
#define MML2_GLYDE_DRACHE_PLAYER_TURN_H
#include "scalar_types.h"
struct Model;
void GlydeDrache_TurnTowardPlayer(struct Model *self, uint32_t maxTurnSpeed, int turnAcceleration);
#endif
