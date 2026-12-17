#ifndef MML2_GEMEINSCHAFT_ENERGY_BALL_WORK_H
#define MML2_GEMEINSCHAFT_ENERGY_BALL_WORK_H

#include "entity.h"

typedef struct GemeinschaftEnergyBallWork {
    union {
        struct {
            int16_t spriteSizes[5];
            int16_t yawAngles[5];
            int16_t pitchAngles[5];
            int16_t distances[5];
        } sprites;
        int16_t initialSpriteValues[20];
    } values;
    int16_t collisionTimer;
    uint8_t delays[5];
    signed char ringRadius;
} GemeinschaftEnergyBallWork;

#define GEMEINSCHAFT_ENERGY_BALL_WORK(e) ((GemeinschaftEnergyBallWork *)&((Model *)(e))->matrix)

#endif
