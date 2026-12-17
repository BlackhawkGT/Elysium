#ifndef MML2_KIMOTOMA_C_PROP_STEPS_H
#define MML2_KIMOTOMA_C_PROP_STEPS_H

#include "models_props.h"

struct Model;

void KimotomaCProps_CheckLifted(struct Model *self, PropData *data);
void FallStagePropUntilHit(struct Model *self);

#endif
