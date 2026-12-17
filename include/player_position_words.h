#ifndef MML2_PLAYER_POSITION_WORDS_H
#define MML2_PLAYER_POSITION_WORDS_H

#include "player_struct.h"

typedef union PlayerPositionWords {
    Player object;
    struct {
        uint8_t _00[offsetof(Player, position.components.x.value)];
        int32_t words[3];
    } position;
} PlayerPositionWords;

#define PLAYER_POSITION_WORDS(player) (((PlayerPositionWords *)(player))->position.words)

#endif
