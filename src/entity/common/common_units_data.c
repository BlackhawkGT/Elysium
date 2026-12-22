#include "blade_arm_wall_flash.h"
#include "colors.h"
#include "common_unit_work.h"
#include "dust_puff_work.h"
#include "palette_fade.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "vacuum_arm_work.h"
#include "wrapped_unit_updates.h"

void VacuumArmVortex_Init(Unit *self, ParticleSet *data);
void VacuumArmVortex_SpinWhileInUse(Unit *self, ParticleSet *data);
void VacuumArmVortex_FadeOut(Unit *self, ParticleSet *data);
void ShiningLaserBeam_Init(Unit *self, ShiningLaserWork *data);
void ShiningLaserBeam_ChargeUp(Unit *unit, ShiningLaserWork *shotData);
void ShiningLaserBeam_FireBeam(Unit *unit, ShiningLaserWork *shotData);
void ShiningLaserBeam_FadeOut(Unit *self, ShiningLaserWork *data);

/* 0x8010AEE4 in COMMON/PL00R07.BIN */
void (*g_vacuumArmVortexStates[])(Unit *self, ParticleSet *data) = {
    VacuumArmVortex_Init,
    VacuumArmVortex_SpinWhileInUse,
    VacuumArmVortex_FadeOut,
};

/* 0x8010BEFC in COMMON/PL00R0B.BIN */
void (*g_shiningLaserBeamStates[])(Unit *self, ShiningLaserWork *data) = {
    ShiningLaserBeam_Init,
    ShiningLaserBeam_ChargeUp,
    ShiningLaserBeam_FireBeam,
    ShiningLaserBeam_FadeOut,
};

/* 0x800DD444 */
DustPuffSettings g_dustPuffSettings[33] = {
    { 0x248080, 0x248080, 128, 32, 16, -16, 0, 8 },
    { 0x248080, 0x248080, 512, 16, 16, -128, -256, 32 },
    { 0, 0x707070, 16, 20, 0, -24, -24, 8 },
    { 0, 0x404040, 4, 8, 0, 20, -32, 8 },
    { 0x248080, 0x248080, 288, 12, 0, -32, 0, 0 },
    { 0, 0x686868, 16, 16, 0, -48, -8, 4 },
    { 0x248080, 0x248080, 288, 12, 0, -32, -64, 0 },
    { 0x404040, 0x303030, 512, 16, 0, -8, -1024, 32 },
    { 0x606060, 0x606060, 512, 32, 0, -64, -64, 8 },
    { 0x306868, 0x306868, 192, 24, 0, -64, -48, 4 },
    { 0x306868, 0x306868, 256, 16, 8, -128, -224, 24 },
    { 0x183838, 0x183838, 192, 16, 8, -128, -224, 24 },
    { 0x248080, 0x248080, 384, 32, 0, -16, -24, 16 },
    { 0x248080, 0x248080, 384, 32, 0, -16, -24, 26 },
    { COLOR_NEUTRAL, 0, 128, 16, 0, -8, 0, 0 },
    { 0x606060, 0, 224, 20, 0, -256, -288, -18 },
    { 0x606060, 0, 224, 16, 0, -256, -512, -32 },
    { 0, 0x686868, 96, 24, 0, -192, 0, 0 },
    { 0, 0x404040, 16, 8, 0, 20, -32, 8 },
    { 0, 0x404040, 16, 8, 0, -20, -32, 8 },
    { 0, 0x707070, 16, 20, 0, -24, 0, 0 },
    { COLOR_NEUTRAL, 0, 160, 16, 0, -24, -32, 0 },
    { COLOR_NEUTRAL, 0, 448, 8, 0, -24, 24, 0 },
    { COLOR_NEUTRAL, 0, 384, 12, 0, -24, 64, 0 },
    { 0x303030, 0, 64, 16, 0, -96, -96, 0 },
    { 0x606060, 0x404040, 320, 16, 0, -192, 0, 0 },
    { 0x202020, 0, 288, 40, 0, -64, -160, 0 },
    { 0x606060, 0x606060, 288, 12, 0, -32, 0, 0 },
    { 0x206060, 0x206060, 256, 16, 0, -4, 0, 6 },
    { 0x206060, 0x206060, 192, 32, 0, -32, 256, 8 },
    { 0x206060, 0x206060, 320, 16, 0, -12, -128, 4 },
    { 0x309090, 0x309090, 160, 16, 0, -96, 0, 12 },
    { 0x303030, 0x30, 1, 16, 0, -16, 0, 0 },
};

void PaletteFade_Init(Unit *self, PaletteFade *fade);
void PaletteFade_BlendKeys(Unit *self, PaletteFade *fade);
void PaletteFade_Finish(Unit *unit, PaletteFade *request);
void DustPuff_Init(Unit *self, DustPuffWork *data);
void DustPuff_DriftAndFade(Unit *self, DustPuffWork *work);
void BladeArmWallFlash_Init(Unit *self);
void MachineGunArmBulletGlow_Init(Unit *self, EnergyBlastGlowData *data);
void MachineGunArmBulletGlow_Draw(Unit *self, EnergyBlastGlowData *data);

/* 0x800DD438 in COMMON/GAME.BIN */
PaletteFadeFunc g_paletteFadeStates[] = {
    PaletteFade_Init,
    PaletteFade_BlendKeys,
    PaletteFade_Finish,
};

/* 0x800DD6D8 in COMMON/GAME.BIN */
DustPuffFunc g_dustPuffStates[] = {
    DustPuff_Init,
    DustPuff_DriftAndFade,
};

/* 0x8010BF0C in COMMON/PL00R0B.BIN */
UnitFunc g_bladeArmWallFlashStates[] = {
    BladeArmWallFlash_Init,
    BladeArmWallFlash_ShrinkAndDraw,
};

/* 0x8010BF00 in COMMON/PL00R0C.BIN */
EnergyBlastGlowFunc g_machineGunArmBulletGlowStates[] = {
    MachineGunArmBulletGlow_Init,
    MachineGunArmBulletGlow_Draw,
};

void GroundImpactRing_Init(Unit *self, uint16_t *data);
void GroundImpactRing_DrawUntilExpired(Unit *self, uint16_t *data);
void ShieldArmBlockFlash_Init(Unit *self, uint16_t *data);
void ShieldArmBlockFlash_DrawUntilExpired(Unit *self, uint16_t *data);
void MachineGunArmHitBurst_Init(Unit *self, uint8_t *data);
void MachineGunArmHitBurst_DrawUntilExpired(Unit *unit, uint8_t *data);

/* 0x800DD6EC in COMMON/GAME.BIN */
void (*g_groundImpactRingStates[])(Unit *self, uint16_t *data) = {
    GroundImpactRing_Init,
    GroundImpactRing_DrawUntilExpired,
};

/* 0x8010BB10 in COMMON/PL00R09.BIN */
void (*g_shieldArmBlockFlashStates[])(Unit *self, uint16_t *data) = {
    ShieldArmBlockFlash_Init,
    ShieldArmBlockFlash_DrawUntilExpired,
};

/* 0x8010BF08 in COMMON/PL00R0C.BIN */
void (*g_machineGunArmHitBurstStates[])(Unit *self, uint8_t *data) = {
    MachineGunArmHitBurst_Init,
    MachineGunArmHitBurst_DrawUntilExpired,
};
