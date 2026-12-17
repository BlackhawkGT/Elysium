/* Weapons are item ids 0-17 (English names from the item name table g_itemNames). Each weapon has upgrade levels for
   up to five stats, stored per weapon at 0x1F4 + weapon * 8 in the player's data (g_weaponLevels);
   g_weaponStats[weapon] points to its rows of stats, one row per level. */
#ifndef MML2_WEAPON_H
#define MML2_WEAPON_H

#include "scalar_types.h"

#define WEAPON_LIFTER 0
#define WEAPON_KICK 1
#define WEAPON_MEGA_BUSTER 2
#define WEAPON_CRUSHER 3
#define WEAPON_BUSTER_CANNON 4
#define WEAPON_HYPER_SHELL 5
#define WEAPON_HOMING_MISSILE 6
#define WEAPON_GROUND_CRAWLER 7
#define WEAPON_VACUUM_ARM 8
#define WEAPON_REFLECTOR_ARM 9
#define WEAPON_SHIELD_ARM 10
#define WEAPON_BLADE_ARM 11
#define WEAPON_SHINING_LASER 12
#define WEAPON_MACHINE_GUN_ARM 13
#define WEAPON_SPREAD_BUSTER 14
#define WEAPON_AQUA_BLASTER 15
#define WEAPON_HUNTER_SEEKER 16
#define WEAPON_DRILL_ARM 17

/* upgradeable stats, used as indexes into a weapon's level bytes and into g_weaponMaxLevels */
#define STAT_ATTACK 0
#define STAT_ENERGY 1
#define STAT_RANGE 2
#define STAT_RAPID 3
#define STAT_SPECIAL 4
#define STAT_COUNT 5 /* stats per level row of the upgrade cost tables */

#define PLAYER_WEAPON_LEVELS 0x1F4 /* player offset of the level bytes (g_weaponLevels) */
#define WEAPON_LEVEL_BYTES 8       /* level bytes per weapon */

/* one row of g_weaponStats[weapon] (one row per level) */
typedef struct WeaponStats {
    int16_t attack;
    int16_t energy; /* for the Mega Buster, the shots alive at once (0x7FFF = unlimited) */
    int16_t range;
    int16_t rapid; /* fire delay (lower fires faster) */
} WeaponStats;

/* one row of an upgrade price table (g_weaponUpgradeCosts[weapon][level]), with the price of the next level of each
   stat (STAT_ATTACK .. STAT_SPECIAL); 0 = that stat has no further level */
typedef struct WeaponUpgradeCosts {
    int32_t costs[STAT_COUNT];
} WeaponUpgradeCosts;

extern WeaponUpgradeCosts *g_weaponUpgradeCosts[];

extern WeaponStats *g_weaponStats[18];

#endif
