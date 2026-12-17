#ifndef MML2_GRAY_PARTICLE_COLORS_H
#define MML2_GRAY_PARTICLE_COLORS_H

#include "scalar_types.h"

void MakeGrayLevelColors(uint32_t *colors, unsigned level);
void MakeFadeLevelColorPair(uint32_t *colors, unsigned level);
void MakeGrayShadeColors(uint32_t *colors, unsigned level);

/* Vertical bend of each strip step, as a shift of the rise per step. */
extern signed char g_stripBends[32];

#endif
