#include "hunter_seeker_updates.h"
#include "scalar_types.h"
#include "scaled_sprite.h"
#include "state_tables.h"

uint32_t HunterSeekerShot_Launch(Model *self, PlayerWeaponData *data);
uint32_t HunterSeekerShot_Despawn(Model *self, PlayerWeaponData *unusedData);

/* 0x8010B1C4 */
uint32_t (*g_hunterSeekerShotStates[3])(Model *, PlayerWeaponData *) = {
    HunterSeekerShot_Launch,
    HunterSeekerShot_FlyAndDraw,
    HunterSeekerShot_Despawn,
};

/* 0x8010B1A4 */
uint32_t g_pl00r0fScaledSpriteColors[4] = {
    0x2020ff,
    0x20c020,
    0x20a0a0,
    0xff2020,
};
