#ifndef MML2_WEAPON_SHOT_STATES_H
#define MML2_WEAPON_SHOT_STATES_H

#include "effects_small.h"

typedef union WeaponShotCountdown {
    PlayerWeaponData data;
    struct {
        uint8_t _00[6];
        int16_t counter;
    } countdown;
} WeaponShotCountdown;

struct CollisionShape;
extern struct CollisionShape g_groundCrawlerShotCollisionShape;
extern struct CollisionShape g_hyperShellShotCollisionShape;

#endif
