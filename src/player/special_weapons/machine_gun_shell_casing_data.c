#include "collision_shape.h"
#include "machine_gun_shell_casing_states.h"

/* 0x8010BEEC */
CollisionShape g_shellCasingCollisionShape = { -8, 8, -8, 8, -8, 8 };

void MachineGunShellCasing_Init(Model *self, EffectModelData *data);
void MachineGunShellCasing_FallAndBounce(Model *self, EffectModelData *state);

/* 0x8010BEF8 in COMMON/PL00R0C.BIN */
MachineGunShellCasingFunc g_machineGunShellCasingStates[] = {
    MachineGunShellCasing_Init,
    MachineGunShellCasing_FallAndBounce,
};
