#include "machine_gun_arm_updates.h"

int MachineGunArmShot_Init(Effect *self, PlayerWeaponData *data);
int MachineGunArmShot_Fly(Effect *self, PlayerWeaponData *data);

/* 0x8010BEE4 in COMMON/PL00R0C.BIN */
int (*g_machineGunArmShotStates[2])(Effect *, PlayerWeaponData *) = {
    MachineGunArmShot_Init,
    MachineGunArmShot_Fly,
};
