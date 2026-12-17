#ifndef MML2_ROCKET_H
#define MML2_ROCKET_H

#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

typedef struct RocketData {
    struct Model *linked;
    struct Model *secondLinked;
    int16_t spotX;
    int16_t spotY;
    int16_t spotZ;
    uint8_t _0E[2];
    int16_t timer;
    int16_t secondTimer;
    int16_t effectTime;
    uint8_t ringRadiusIndex;
    uint8_t linkedEffectsFlags;
    uint8_t _18[8];
} RocketData;

extern CollisionShape g_rocketCollisionShape;
extern ActorFunc g_rocketStates[];
extern ActorFunc g_rocketSteps[];
extern int16_t g_rocketRingRadii[];

void Rocket_DrawRandomAngleSprite(Actor *self);
void Rocket_DrawRandomAngleSpriteAdditive(Actor *self);

#define ROCKET_DATA(e) ((RocketData *)&(e)->data)

#endif
