#ifndef MML2_AFTER_FORBIDDEN_PROPS_STATES_H
#define MML2_AFTER_FORBIDDEN_PROPS_STATES_H

#include "effect_functions.h"

extern ModelFunc g_afterForbiddenIslandPropsStates[3];
extern ModelFunc *g_afterForbiddenIslandPropsVariantSteps[2];

void AfterForbiddenIslandProps_RunVariantSceneStep(struct Model *self);

#endif
