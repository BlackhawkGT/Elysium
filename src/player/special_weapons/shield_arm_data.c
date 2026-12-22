#include "shield_arm_shield.h"

void ShieldArmShield_Init(Model *self, ShieldArmShieldWork *data);
void ShieldArmShield_Hold(Model *self, ShieldArmShieldWork *state);

/* 0x8010BAF4 in COMMON/PL00R09.BIN */
ShieldArmShieldFunc g_shieldArmShieldStates[] = {
    ShieldArmShield_Init,
    ShieldArmShield_Hold,
};
