#include "weapon.h"

/* Attack, energy, range and fire delay of each weapon at each level. */
extern WeaponStats g_kickStats[];
extern WeaponStats g_megaBusterStats[];
extern WeaponStats g_crusherStats[];
extern WeaponStats g_busterCannonStats[];
extern WeaponStats g_hyperShellStats[];
extern WeaponStats g_homingMissileStats[];
extern WeaponStats g_groundCrawlerStats[];
extern WeaponStats g_vacuumArmStats[];
extern WeaponStats g_reflectorArmStats[];
extern WeaponStats g_shieldArmStats[];
extern WeaponStats g_bladeArmStats[];
extern WeaponStats g_shiningLaserStats[];
extern WeaponStats g_machineGunArmStats[];
extern WeaponStats g_spreadBusterStats[];
extern WeaponStats g_aquaBlasterStats[];
extern WeaponStats g_hunterSeekerStats[];
extern WeaponStats g_drillArmStats[];

/* 0x800DCA58 */
/* Indexed by weapon, then by the player's level in the stat. */
WeaponStats *g_weaponStats[18] = {
    0,                    /* WEAPON_LIFTER */
    g_kickStats,          /* WEAPON_KICK */
    g_megaBusterStats,    /* WEAPON_MEGA_BUSTER */
    g_crusherStats,       /* WEAPON_CRUSHER */
    g_busterCannonStats,  /* WEAPON_BUSTER_CANNON */
    g_hyperShellStats,    /* WEAPON_HYPER_SHELL */
    g_homingMissileStats, /* WEAPON_HOMING_MISSILE */
    g_groundCrawlerStats, /* WEAPON_GROUND_CRAWLER */
    g_vacuumArmStats,     /* WEAPON_VACUUM_ARM */
    g_reflectorArmStats,  /* WEAPON_REFLECTOR_ARM */
    g_shieldArmStats,     /* WEAPON_SHIELD_ARM */
    g_bladeArmStats,      /* WEAPON_BLADE_ARM */
    g_shiningLaserStats,  /* WEAPON_SHINING_LASER */
    g_machineGunArmStats, /* WEAPON_MACHINE_GUN_ARM */
    g_spreadBusterStats,  /* WEAPON_SPREAD_BUSTER */
    g_aquaBlasterStats,   /* WEAPON_AQUA_BLASTER */
    g_hunterSeekerStats,  /* WEAPON_HUNTER_SEEKER */
    g_drillArmStats,      /* WEAPON_DRILL_ARM */
};

/* 0x800DC830 */
WeaponStats g_kickStats[1] = {
    { 4, 32767, 0, 0 },
};

/* 0x800DC838 */
WeaponStats g_megaBusterStats[8] = {
    { 8, 3, 14, 7 },  { 10, 4, 16, 6 }, { 12, 5, 18, 5 },  { 16, 6, 22, 4 },
    { 20, 7, 26, 3 }, { 24, 9, 32, 2 }, { 32, 11, 40, 1 }, { 40, 13, 48, 0 },
};

/* 0x800DC878 */
WeaponStats g_crusherStats[4] = {
    { 16, 2048, 0, 0 },
    { 32, 3072, 0, 0 },
    { 48, 4096, 0, 0 },
    { 64, 5120, 0, 0 },
};

/* 0x800DC898 */
WeaponStats g_busterCannonStats[4] = {
    { 64, 2048, 12, 0 },
    { 80, 3072, 14, 0 },
    { 96, 4096, 16, 0 },
    { 128, 5120, 18, 0 },
};

/* 0x800DC8B8 */
WeaponStats g_hyperShellStats[4] = {
    { 64, 2048, 16, 3 },
    { 80, 3072, 21, 2 },
    { 96, 4096, 26, 1 },
    { 112, 5120, 32, 0 },
};

/* 0x800DC8D8 */
WeaponStats g_homingMissileStats[4] = {
    { 32, 2048, 24, 3 },
    { 40, 3072, 28, 2 },
    { 48, 4096, 32, 1 },
    { 64, 32767, 36, 0 },
};

/* 0x800DC8F8 */
WeaponStats g_groundCrawlerStats[4] = {
    { 32, 2048, 48, 3 },
    { 40, 3072, 56, 2 },
    { 48, 4096, 64, 1 },
    { 64, 5120, 72, 0 },
};

/* 0x800DC918 */
WeaponStats g_vacuumArmStats[4] = {
    { 0, 512, 2047, 0 },
    { 0, 1024, 4095, 0 },
    { 0, 2048, 8191, 0 },
    { 0, 32767, 32767, 0 },
};

/* 0x800DC938 */
WeaponStats g_reflectorArmStats[4] = {
    { 8, 4096, 16, 3 },
    { 14, 5120, 24, 2 },
    { 20, 6144, 32, 1 },
    { 32, 7168, 40, 0 },
};

/* 0x800DC958 */
WeaponStats g_shieldArmStats[4] = {
    { 0, 1024, 0, 0 },
    { 0, 2048, 0, 0 },
    { 0, 4096, 0, 0 },
    { 0, 32767, 0, 0 },
};

/* 0x800DC978 */
WeaponStats g_bladeArmStats[4] = {
    { 32, 512, 1536, 0 },
    { 64, 1024, 2048, 0 },
    { 96, 2048, 2560, 0 },
    { 128, 32767, 3072, 0 },
};

/* 0x800DC998 */
WeaponStats g_shiningLaserStats[4] = {
    { 4, 512, 12, 0 },
    { 8, 1024, 16, 0 },
    { 16, 2048, 20, 0 },
    { 32, 32767, 24, 0 },
};

/* 0x800DC9B8 */
WeaponStats g_machineGunArmStats[4] = {
    { 12, 2048, 12, 3 },
    { 16, 3072, 14, 2 },
    { 20, 4096, 16, 1 },
    { 24, 5120, 18, 0 },
};

/* 0x800DC9D8 */
WeaponStats g_spreadBusterStats[4] = {
    { 8, 2048, 12, 3 },
    { 16, 3072, 14, 2 },
    { 24, 4096, 16, 1 },
    { 32, 5120, 18, 0 },
};

/* 0x800DC9F8 */
WeaponStats g_aquaBlasterStats[4] = {
    { 0, 32767, 12, 0 },
    { 0, 32767, 14, 0 },
    { 0, 32767, 16, 0 },
    { 0, 32767, 18, 0 },
};

/* 0x800DCA18 */
WeaponStats g_hunterSeekerStats[4] = {
    { 4, 2048, 128, 0 },
    { 8, 3072, 192, 0 },
    { 12, 4096, 256, 0 },
    { 16, 5120, 384, 0 },
};

/* 0x800DCA38 */
WeaponStats g_drillArmStats[4] = {
    { 8, 256, 0, 0 },
    { 16, 512, 0, 0 },
    { 32, 1024, 0, 0 },
    { 64, 2048, 0, 0 },
};
