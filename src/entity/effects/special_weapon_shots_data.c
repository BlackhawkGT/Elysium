#include "weapon_functions.h"
#include "effects_small.h"
#include "player_data.h"
#include "aqua_blaster_spray.h"
#include "collision_shape.h"

void ShiningLaserEffect_Init(Effect *self, BladeArmBeamData *data);
void ShiningLaserEffect_FireWhileHeld(Effect *self, BladeArmBeamData *data);
void ShiningLaserEffect_FadeOut(Effect *self, BladeArmBeamData *data);
int SpreadBusterShot_Init(Effect *self, PlayerWeaponData *data);
int SpreadBusterShot_Fly(Effect *self, PlayerWeaponData *data);
void AquaBlasterSpray_Init(Effect *self, struct AquaBlasterSprayData *data, struct AquaBlasterTrailData *unusedTrail);
void AquaBlasterSpray_SprayWhileHeld(Effect *self, struct AquaBlasterSprayData *data,
                                     struct AquaBlasterTrailData *trail);
void AquaBlasterSpray_FinishTrail(Effect *self, struct AquaBlasterSprayData *data, struct AquaBlasterTrailData *trail);
uint32_t HunterSeekerMissile_Init(Effect *self, PlayerWeaponData *data);
uint32_t HunterSeekerMissile_SeekLockedTarget(Effect *self, PlayerWeaponData *data);

/* 0x8010BEB0 in COMMON/PL00R0B.BIN */
ShiningLaserEffectFunc g_shiningLaserEffectStates[] = {
    ShiningLaserEffect_Init,
    ShiningLaserEffect_FireWhileHeld,
    ShiningLaserEffect_FadeOut,
};

/* 0x8010BEBC in COMMON/PL00R0B.BIN */
uint32_t g_shiningLaserColorCodes[16] = { 0x3AA0A0A0, 0x3AB0B090, 0x3AE0E060, 0x3AF0F030, 0x3AFFFF00, 0x3AC0FF40,
                                          0x3A80FF80, 0x3A40FFC0, 0x3A00FFFF, 0x3A40C0FF, 0x3A8080FF, 0x3AC040FF,
                                          0x3AFF00FF, 0x3AE830E8, 0x3AD060D0, 0x3AB890B8 };

/* 0x8010AFB0 in COMMON/PL00R0D.BIN */
SpreadBusterShotFunc g_spreadBusterShotStates[] = {
    SpreadBusterShot_Init,
    SpreadBusterShot_Fly,
};

/* 0x8010B288 in COMMON/PL00R0E.BIN */
AquaBlasterSprayStateFunc g_aquaBlasterSprayStates[] = {
    AquaBlasterSpray_Init,
    AquaBlasterSpray_SprayWhileHeld,
    AquaBlasterSpray_FinishTrail,
    AquaBlasterSpray_SprayUnderwater,
};

/* 0x8010B19C in COMMON/PL00R0F.BIN */
HunterSeekerMissileFunc g_hunterSeekerMissileStates[] = {
    HunterSeekerMissile_Init,
    HunterSeekerMissile_SeekLockedTarget,
};

/* 0x8010AFA4 in COMMON/PL00R0D.BIN */
CollisionShape g_spreadBusterShotCollisionShape = { -32, 32, -16, 16, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_special_weapon_shots_data[] = {
    {"COMMON/PL00R0B.BIN", (void *)&g_shiningLaserColorCodes, sizeof(g_shiningLaserColorCodes)},
    {"COMMON/PL00R0B.BIN", (void *)&g_shiningLaserEffectStates, sizeof(g_shiningLaserEffectStates)},
    {"COMMON/PL00R0D.BIN", (void *)&g_spreadBusterShotCollisionShape, sizeof(g_spreadBusterShotCollisionShape)},
    {"COMMON/PL00R0D.BIN", (void *)&g_spreadBusterShotStates, sizeof(g_spreadBusterShotStates)},
    {"COMMON/PL00R0E.BIN", (void *)&g_aquaBlasterSprayStates, sizeof(g_aquaBlasterSprayStates)},
    {"COMMON/PL00R0F.BIN", (void *)&g_hunterSeekerMissileStates, sizeof(g_hunterSeekerMissileStates)},
    {0},
};
