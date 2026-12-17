#ifndef MML2_SMALL_AMISTAL_H
#define MML2_SMALL_AMISTAL_H

#include "entity.h"
#include "models_misc.h"

#define SMALL_AMISTAL_DATA(model) ((SmallAmistalData *)&(model)->data)

void SmallAmistal_Explode(Model *self);
void SmallAmistal_AddHitSphere(Model *self);
void SmallAmistal_MoveWithCollision(Model *self);

#endif
