#ifndef MML2_MAIN_RESOURCE_BITS_H
#define MML2_MAIN_RESOURCE_BITS_H

#include "gameplay_state.h"

/* Flag i of a 32-flag word is bit 31 - i. */
#define STAGE_FLAG_BIT(i) (0x80000000u >> (i))

void SetStageFlag(uint32_t index);
void ClearStageFlag(uint32_t index);
int IsStageFlagSet(uint32_t index);

#endif
