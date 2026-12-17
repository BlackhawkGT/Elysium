#include "common_entity_dispatchers.h"
#include "entity_pool_updates.h"
#include "palette_fade.h"
#include "blade_arm_wall_flash.h"
#include "dust_puff_work.h"
#include "state_tables.h"
#include "handler_tables.h"
#include "parachute_cord.h"
#include "drill_bon_bomb_tether.h"
#include "rising_puff_sprites.h"

void IcefieldAurora_Init(Unit *self);
void IcefieldAurora_Draw(Unit *self);

/* 0x800F2EE0 in DAT/ST11T.BIN */
UnitFunc g_icefieldAuroraStates[2] = {
    IcefieldAurora_Init,
    IcefieldAurora_Draw,
};

void InitAnimatedSpriteUnit(Unit *self);
void PlaySpriteFrameAnimation(Unit *unit);
void PaletteFade_Init(Unit *self, PaletteFade *fade);
void PaletteFade_BlendKeys(Unit *self, PaletteFade *fade);
void PaletteFade_Finish(Unit *unit, PaletteFade *request);
void DustPuff_Init(Unit *self, DustPuffWork *data);
void DustPuff_DriftAndFade(Unit *self, DustPuffWork *work);
void GroundImpactRing_Init(Unit *self, uint16_t *data);
void GroundImpactRing_DrawUntilExpired(Unit *self, uint16_t *data);

/* 0x800DD414 in COMMON/GAME.BIN */
UnitFunc g_spriteUnitStates[] = {
    InitAnimatedSpriteUnit,
    PlaySpriteFrameAnimation,
};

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

/* 0x800DD6EC in COMMON/GAME.BIN */
void (*g_groundImpactRingStates[])(Unit *self, uint16_t *data) = {
    GroundImpactRing_Init,
    GroundImpactRing_DrawUntilExpired,
};

void ShieldArmBlockFlash_Init(Unit *self, uint16_t *data);
void ShieldArmBlockFlash_DrawUntilExpired(Unit *self, uint16_t *data);
void BladeArmWallFlash_Init(Unit *self);
void MachineGunArmBulletGlow_Init(Unit *self, EnergyBlastGlowData *data);
void MachineGunArmBulletGlow_Draw(Unit *self, EnergyBlastGlowData *data);
void MachineGunArmHitBurst_Init(Unit *self, uint8_t *data);
void MachineGunArmHitBurst_DrawUntilExpired(Unit *unit, uint8_t *data);

/* 0x8010BB10 in COMMON/PL00R09.BIN */
void (*g_shieldArmBlockFlashStates[])(Unit *self, uint16_t *data) = {
    ShieldArmBlockFlash_Init,
    ShieldArmBlockFlash_DrawUntilExpired,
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

/* 0x8010BF08 in COMMON/PL00R0C.BIN */
void (*g_machineGunArmHitBurstStates[])(Unit *self, uint8_t *data) = {
    MachineGunArmHitBurst_Init,
    MachineGunArmHitBurst_DrawUntilExpired,
};

void InitColorBurstUnit(Unit *self, uint8_t *data);
void DrawWorldTriangleUntilExpired(Unit *self, uint8_t *rays);
void DrawFadingSpriteUntilExpired(Unit *self, uint8_t *data);

/* 0x800DD42C in COMMON/GAME.BIN */
void (*g_colorBurstUnitStates[])(Unit *self, uint8_t *data) = {
    InitColorBurstUnit,
    DrawWorldTriangleUntilExpired,
    DrawFadingSpriteUntilExpired,
};

/* 0x80100F44 in DAT/ST27T.BIN */
UnitFunc g_saulKadaRuinsBAnimatedSpriteUnitStates[] = {
    StartRisingPuffsWhenVisible,
    DrawRisingPuffSprites,
    DespawnUnit,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_common_animated_sprite_and_color_burst_data[] = {
    {"COMMON/GAME.BIN", (void *)&g_dustPuffStates, sizeof(g_dustPuffStates)},
    {"COMMON/GAME.BIN", (void *)&g_paletteFadeStates, sizeof(g_paletteFadeStates)},
    {"COMMON/GAME.BIN", (void *)&g_spriteUnitStates, sizeof(g_spriteUnitStates)},
    {"COMMON/PL00R0B.BIN", (void *)&g_bladeArmWallFlashStates, sizeof(g_bladeArmWallFlashStates)},
    {"COMMON/PL00R0C.BIN", (void *)&g_machineGunArmBulletGlowStates, sizeof(g_machineGunArmBulletGlowStates)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAuroraStates, sizeof(g_icefieldAuroraStates)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAuroraStates, sizeof(g_icefieldAuroraStates)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldAuroraStates, sizeof(g_icefieldAuroraStates)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldAuroraStates, sizeof(g_icefieldAuroraStates)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBAnimatedSpriteUnitStates, sizeof(g_saulKadaRuinsBAnimatedSpriteUnitStates)},
    {0},
};
