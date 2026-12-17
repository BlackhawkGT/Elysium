#ifndef MML2_BIRDBOT_UPDATE_STATES_H
#define MML2_BIRDBOT_UPDATE_STATES_H

#include "scalar_types.h"

struct Actor;
extern void (*g_birdbotVariant0States[])(struct Actor *);
extern void (*g_glydesBaseEnemySteps[])(uint8_t *);
extern void (*g_birdbotNinoRoofVariant1States[])(struct Actor *);

void Birdbot_NinoRoof_InitVariant1(struct Actor *self);
void Birdbot_NinoRoof_Variant1_RunStep(struct Actor *self);
void Birdbot_CalincaTundra_RunStep(struct Actor *self);

#endif
