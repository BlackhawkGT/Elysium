#ifndef MML2_SERA_FIRST_FORM_STATES_H
#define MML2_SERA_FIRST_FORM_STATES_H

#include "entity.h"
#include "sera.h"

typedef void (*SeraFirstFormStateFunc)(Actor *self, SeraFirstFormData *data);

extern SeraFirstFormStateFunc g_seraFirstFormStates[3];
extern SeraFirstFormStateFunc g_seraFirstFormFightSteps[];

void SeraFirstForm_Init(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_Fight(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_PlayDefeatAnimation(Actor *self, SeraFirstFormData *data);
void UpdateSeraFirstForm(Actor *self);

#endif
