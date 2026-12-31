#ifndef MML2_SERVBOT_COMMON_CALLBACKS_H
#define MML2_SERVBOT_COMMON_CALLBACKS_H

#include "scalar_types.h"

struct Actor;

typedef struct ServbotHomeSide {
    int16_t x;
    int16_t z;
} ServbotHomeSide;

extern ServbotHomeSide g_servbotHomeSides[2];

void Servbot_AlignHeadingWithPart(struct Actor *self);

void Servbot_Common_BounceAndLand(struct Actor *self);
void Servbot_Common_Startle(struct Actor *self);
void Servbot_Common_WalkAround(struct Actor *self);
void Servbot_Common_KnockedBack(struct Actor *self);

extern unsigned char g_servbotLyingTimes[16];
extern unsigned char g_servbotDazedTimes[16];
extern unsigned char g_servbotWalkTimes[16];

void Servbot_Common_ChooseWalkOrStartle(struct Actor *self);
void Servbot_Common_FallBackward(struct Actor *self);
void Servbot_Common_GetUpFromBack(struct Actor *self);
void Servbot_Common_FallForward(struct Actor *self);
void Servbot_Common_GetUpFromFront(struct Actor *self);
void Servbot_Common_KnockedBackAfterDefeat(struct Actor *self);
void Servbot_Common_SpawnRisingSmokeRandomly(struct Actor *self);
void Servbot_Common_HopBackward(struct Actor *self);
void Servbot_Common_FallAfterBump(struct Actor *self);
void Servbot_Common_WatchThenHop(struct Actor *self);
void Servbot_UpdateHitSpheres(Actor *self);

#endif
