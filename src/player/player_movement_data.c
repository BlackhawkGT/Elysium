#include "player_animation_weapon_tables.h"
#include "player_struct.h"

/* 0x800DC66C */
FaceSequenceStep g_playerEyeSequence0[3] = {
    { 0, 16, 63, 0 },
    { 2, 1, 0, 0 },
    { 1, 1, 0, -128 },
};

/* 0x800DC678 */
FaceSequenceStep g_playerEyeSequence1[1] = {
    { 3, 0, 0, -1 },
};

/* 0x800DC67C */
PlayerAnimationWeaponTables g_playerAnimationWeaponTables = {
    { g_playerEyeSequence0, g_playerEyeSequence1 },
    { 0, 0, 0, 255 },
    { 3, 0, 0, 255 },
    { (FaceSequenceStep *)g_playerAnimationWeaponTables.mouthSequence0,
      (FaceSequenceStep *)g_playerAnimationWeaponTables.mouthSequence1 },
    { 3, 6, 10, 13 },
};
