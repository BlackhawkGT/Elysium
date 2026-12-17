#ifndef MML2_DIALOGUE_STATES_H
#define MML2_DIALOGUE_STATES_H

#include "dialogue_event.h"
#include "state_tables.h"

extern void (*g_dialogueStates[])(DialogueEvent *dialogue);

#endif
