#ifndef MML2_PLAYER_ANIMATION_WEAPON_TABLES_H
#define MML2_PLAYER_ANIMATION_WEAPON_TABLES_H

#include "scalar_types.h"

typedef struct WeaponMaximumLevels {
    uint8_t attack, energy, range, rapid, special;
    uint8_t unused[3];
} WeaponMaximumLevels;

typedef struct PlayerAnimationWeaponTables {
    struct FaceSequenceStep *eyeSequences[2];
    uint8_t mouthSequence0[4];
    uint8_t mouthSequence1[4];
    struct FaceSequenceStep *mouthSequences[2];
    uint8_t statusTrailBodyParts[4];
} PlayerAnimationWeaponTables;
extern PlayerAnimationWeaponTables g_playerAnimationWeaponTables;
/* One row for each weapon that can be upgraded, from the Crusher on. */
extern WeaponMaximumLevels g_weaponMaxLevels[15];
#define g_playerEyeSequences (g_playerAnimationWeaponTables.eyeSequences)
#define g_playerMouthSequences (g_playerAnimationWeaponTables.mouthSequences)
#define g_statusTrailBodyParts (g_playerAnimationWeaponTables.statusTrailBodyParts)

#endif
