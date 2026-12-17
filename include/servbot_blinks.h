#ifndef MML2_SERVBOT_BLINKS_H
#define MML2_SERVBOT_BLINKS_H

#include "entity.h"

typedef struct ServbotSceneData {
    signed char headTurn;
    uint8_t holdAnimation;
    uint8_t blinkTimer;
    signed char blinkStep;
    uint8_t eyesSet;
    uint8_t _05[0x1B];
} ServbotSceneData;

typedef struct ServbotBlink {
    signed char frame;
    signed char duration;
    signed char lastRow;
    uint8_t _03;
} ServbotBlink;

#define SERVBOT_SCENE_DATA(e) ((ServbotSceneData *)&(e)->data)

extern ServbotBlink g_servbotBlinks[8];
void Servbot_AnimateBlink(Actor *self);

#endif
