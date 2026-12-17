#ifndef MML2_SERA_SECOND_FORM_H
#define MML2_SERA_SECOND_FORM_H

#include "entity.h"
#include "handler_tables.h"
#include "sera.h"

extern Handler g_seraSecondFormStates[];

typedef void (*SeraSecondFormStateFunc)(Actor *self, SeraSecondFormData *data);
extern SeraSecondFormStateFunc g_seraSecondFormFightSteps[];

int SeraSecondForm_TakeDamage(Actor *self, SeraSecondFormData *hit);

#endif
