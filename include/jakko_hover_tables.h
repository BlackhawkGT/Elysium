#ifndef MML2_JAKKO_HOVER_TABLES_H
#define MML2_JAKKO_HOVER_TABLES_H

#include "scalar_types.h"

extern signed char g_jakkoHoverWaits[16];
extern int16_t g_jakkoAttackRanges[];
int ComputeSquaredRatio(int divisor, int amount);

/* Some settings read past the four attack ranges into the data that follows. */
#define JAKKO_MANDA_ATTACK_RANGE(setting) (*(int16_t *)((uint8_t *)&g_jakkoAttackRanges + (setting) * 2))

#endif
