#ifndef MML2_SHIELD_ARM_SHIELD_H
#define MML2_SHIELD_ARM_SHIELD_H

#include "entity.h"

typedef union ShieldArmShieldWork {
    struct {
        uint16_t _00[3];
        uint16_t frame;
        uint16_t shrinkTimer;
        uint16_t soundTimer;
        uint16_t angles[48];
    } fields;
    uint16_t words[54];
} ShieldArmShieldWork;

void DrawShieldArmShield(Model *self, ShieldArmShieldWork *state);

typedef void (*ShieldArmShieldFunc)(Model *self, ShieldArmShieldWork *data);
extern ShieldArmShieldFunc g_shieldArmShieldStates[];

#endif
