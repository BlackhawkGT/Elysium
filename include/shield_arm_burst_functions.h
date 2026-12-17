#ifndef MML2_SHIELD_ARM_BURST_FUNCTIONS_H
#define MML2_SHIELD_ARM_BURST_FUNCTIONS_H

#include "entity.h"
#include "shield_arm_burst_work.h"

void ShieldArmBurst_TestHits(Model *self, ShieldArmBurstWork *data);
void DrawShieldArmBurst(Model *self, ShieldArmBurstWork *data);

typedef void (*ShieldArmBurstFunc)(Model *self, ShieldArmBurstWork *data);
extern ShieldArmBurstFunc g_shieldArmBurstStates[];

#endif
