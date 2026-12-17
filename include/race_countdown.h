#ifndef MML2_RACE_COUNTDOWN_H
#define MML2_RACE_COUNTDOWN_H

#include "scalar_types.h"

typedef struct RaceCountdownSprite {
    uint16_t timer;
    uint8_t textureU;
    uint8_t textureV;
    uint16_t tint;
} RaceCountdownSprite;

extern RaceCountdownSprite *g_raceCountdown;

#endif
