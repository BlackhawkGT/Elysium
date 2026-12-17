#include "wrapped_weapon_updates.h"

uint32_t BusterCannonShot_Init(Effect *self, PlayerWeaponData *data);
uint32_t DespawnEffect(Effect *self, PlayerWeaponData *unusedData);

/* 0x8010B7E8 in COMMON/PL00R03.BIN */
uint32_t (*g_busterCannonShotStates[3])(Effect *, PlayerWeaponData *) = {
    BusterCannonShot_Init,
    BusterCannonShot_Fly,
    DespawnEffect,
};
