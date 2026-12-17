#ifndef MML2_FOUNDER_STATUE_CARRY_H
#define MML2_FOUNDER_STATUE_CARRY_H

#include "founder_statue_work.h"
#include "entity.h"
#include "struct_copies.h"

extern PaddedShortVector g_founderStatueCarryPoint;

int KimotomaFounderStatue_ApplyDamage(Model *self);
void SetKimotomaFounderStatueHitSphere(Model *self);

#define scaleVector (*(LongVector *)FAST_MEMORY(0x1F800160))
#define rotatedCarry (*(PaddedShortVector *)FAST_MEMORY(0x1F800120))

#endif
