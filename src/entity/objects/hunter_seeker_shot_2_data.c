#include "hunter_seeker_updates.h"

uint32_t HunterSeekerShot_Launch(Model *self, PlayerWeaponData *data);
uint32_t HunterSeekerShot_Despawn(Model *self, PlayerWeaponData *unusedData);

/* 0x8010B1C4 */
uint32_t (*g_hunterSeekerShotStates[3])(Model *, PlayerWeaponData *) = {
    HunterSeekerShot_Launch,
    HunterSeekerShot_FlyAndDraw,
    HunterSeekerShot_Despawn,
};
