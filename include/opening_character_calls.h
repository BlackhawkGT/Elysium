#ifndef MML2_OPENING_CHARACTER_CALLS_H
#define MML2_OPENING_CHARACTER_CALLS_H

#include "part_swap_sequence.h"

struct Actor;

void Barrell_OpeningPart1_StepPartSwap(struct Actor *self, PartSwapSequence *sequence);
void Reporter_Stage02_StepPartSwap(struct Actor *self, PartSwapSequence *sequence);

#endif
