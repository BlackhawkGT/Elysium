#ifndef MML2_PLAYER_WEAPON_ENERGY_STATS_H
#define MML2_PLAYER_WEAPON_ENERGY_STATS_H

#include "scalar_types.h"

typedef struct WeaponEnergyStats {
    int16_t recharge, shotCost, maxEnergy, unused;
} WeaponEnergyStats;

extern WeaponEnergyStats g_specialWeaponEnergyStats[];

#endif
