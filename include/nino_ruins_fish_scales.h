#ifndef MML2_NINO_RUINS_FISH_SCALES_H
#define MML2_NINO_RUINS_FISH_SCALES_H

#include "scalar_types.h"

/* Width, height and length deltas and one pad byte for each of the seven spawn settings. */
extern uint8_t g_ninoRuinsFishScales[28];
#define NINO_RUINS_FISH_DARTING 0x4
/* Darting away from the player or a shot; its body then knocks down. */
#define NINO_RUINS_FISH_STARTLED 0x20
#define NINO_RUINS_FISH_IGNORES_HITS 0x2
#define NINO_RUINS_FISH_BOUNCES 0x40

#endif
