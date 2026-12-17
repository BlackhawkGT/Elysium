#ifndef MML2_GAME_PLAYER_ANIMATION_H
#define MML2_GAME_PLAYER_ANIMATION_H

#include "scalar_types.h"
#include "player_struct.h"

#pragma pack(push, 1)
typedef union PlayerRatingBytes {
    uint32_t word;
    uint8_t bytes[4];
} PlayerRatingBytes;
#pragma pack(pop)

typedef struct PlayerRatingPair {
    PlayerRatingBytes busterRatings;
    PlayerRatingBytes busterExtraRatings;
} PlayerRatingPair;

typedef struct SavedPlayerState {
    uint16_t maxLife;
    uint8_t specialWeapon;
    uint8_t equippedSpecialWeapon;
    uint8_t _04;
    uint8_t helmet;
    uint8_t shoes;
    uint8_t armor;
    uint8_t strengthLevel;
    uint8_t _09;
    PlayerRatingPair ratings;
} SavedPlayerState;

#pragma pack(push, 2)
typedef union PlayerTransientStateData {
    Player player;
    struct {
        uint8_t _00[offsetof(Player, weaponLevels) + 16];
        PlayerRatingPair values;
    } ratings;
} PlayerTransientStateData;
#pragma pack(pop)

extern SavedPlayerState g_savedPlayerState;

void ResetPlayerTransientState(void);
void RequestPlayerAnimation(int animation, int frame, int restartAnimation);

#endif
