#ifndef MML2_SHARUKURUSU_STATES_H
#define MML2_SHARUKURUSU_STATES_H

#include "state_tables.h"

extern ActorFunc g_sharukurusuStates[3];
extern ActorFunc g_sharukurusuVariant1States[3];
extern ActorFunc g_sharukurusuVariant1Steps[1];

typedef struct SharukurusuSurfaceData {
    uint16_t surfaceAngles[8];
    uint16_t resurfaceApproachAngles[2];
} SharukurusuSurfaceData;
extern SharukurusuSurfaceData g_sharukurusuSurfaceData;

/* The search can continue into the first approach angle after the eight normal spots. */
#define SHARUKURUSU_SURFACE_ANGLES (*(uint16_t(*)[10])(void *)&g_sharukurusuSurfaceData)

void Sharukurusu_Variant1_FadeIn(Actor *self);
void Sharukurusu_FadeIn(Actor *self);
void Sharukurusu_FadeOut(Actor *self);

#endif
