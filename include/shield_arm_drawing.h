#ifndef MML2_SHIELD_ARM_DRAWING_H
#define MML2_SHIELD_ARM_DRAWING_H

#include "effect_light.h"
#include "libgte.h"
#include "player_record.h"
#include "shield_arm_shield.h"

extern uint32_t g_shieldArmShieldColors[8];

typedef struct ShieldArmBurstEffectPacket {
    EffectLight light;
    uint32_t uv0Clut;
    uint32_t uv1Tpage;
} ShieldArmBurstEffectPacket;

#endif
