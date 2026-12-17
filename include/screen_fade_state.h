#ifndef MML2_SCREEN_FADE_STATE_H
#define MML2_SCREEN_FADE_STATE_H
#include "scalar_types.h"
typedef struct ScreenFadeState {
    uint8_t kind;
    signed char phase;
    uint8_t wipeStep;
    uint8_t wipeVersion;
    signed char wipeTimer;
    uint8_t _05[3];
    signed char overlay;
    signed char direction;
    uint8_t keepPacketBank;
    uint8_t _0B;
    int16_t speed;
    int16_t level;
    int16_t texturePage;
} ScreenFadeState;
extern ScreenFadeState g_screenFadeState;
#endif
