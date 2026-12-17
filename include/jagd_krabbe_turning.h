#ifndef MML2_JAGD_KRABBE_TURNING_H
#define MML2_JAGD_KRABBE_TURNING_H

#include "scalar_types.h"

struct Actor;
void JagdKrabbe_TurnTowardSavedAngle(struct Actor *self);
void JagdKrabbe_TurnTowardAngleSlowly(struct Actor *self, uint32_t targetAngle);

void FireJagdKrabbeShot(struct Actor *self);

#if MML2_REGION_JP
#define JAGD_KRABBE_ATTACK_TURN_RANGE 16
#else
#define JAGD_KRABBE_ATTACK_TURN_RANGE 32
#endif

#endif
