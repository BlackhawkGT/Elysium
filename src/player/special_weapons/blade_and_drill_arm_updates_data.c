#include "blade_and_drill_arm_updates.h"
#include "blade_arm_beam.h"
#include "effects_small.h"
#include "state_tables.h"

void BladeArmEffect_Start(Effect *self, ZetsabreTrail *trail);
void BladeArmEffect_Fire(Effect *self, ZetsabreTrail *trail);
void LaunchDrillArm(Effect *self, PlayerWeaponData *data);
void SpinDrillArm(Effect *self, PlayerWeaponData *data);

/* 0x8010B470 in COMMON/PL00R0A.BIN */
void (*g_bladeArmEffectStates[])(void *, void *) = {
    BladeArmEffect_Start,
    BladeArmEffect_Fire,
};

/* 0x8010ABE8 in COMMON/PL00R10.BIN */
void (*g_shotLauncherStates[])(Effect *self, PlayerWeaponData *data) = {
    LaunchDrillArm,
    SpinDrillArm,
};
