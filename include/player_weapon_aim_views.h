#ifndef MML2_PLAYER_WEAPON_AIM_VIEWS_H
#define MML2_PLAYER_WEAPON_AIM_VIEWS_H

#include "entity.h"
#include "player_struct.h"

typedef struct WeaponAimPoint {
    int16_t x, y, z, pad;
} WeaponAimPoint;

typedef union EffectAimData {
    Effect object;
    struct {
        uint8_t _00[offsetof(Effect, aimPoint.x)];
        WeaponAimPoint aimPoint;
    } targeting;
} EffectAimData;

typedef union PlayerAimData {
    Player object;
    struct {
        uint8_t _00[offsetof(Player, lockOnAimPoint.x)];
        WeaponAimPoint lockOnAimPoint;
        WeaponAimPoint nearbyAimPoint;
    } targeting;
} PlayerAimData;

#define EFFECT_AIM_DATA(effect) ((EffectAimData *)(effect))
#define PLAYER_AIM_DATA(player) ((PlayerAimData *)(player))

#endif
