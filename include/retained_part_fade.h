#ifndef MML2_RETAINED_PART_FADE_H
#define MML2_RETAINED_PART_FADE_H

#include "entity.h"

extern signed char g_klaymoorPartFadeStarts[16];

uint32_t FadeInActorPartsByDelay(Actor *self, short *fadeLevel);

#endif
