#ifndef MML2_CRUSHER_BLAST_STATES_H
#define MML2_CRUSHER_BLAST_STATES_H

#include "crusher_blast_work.h"
#include "entity.h"
#include "state_tables.h"

extern void (*g_crusherBlastStates[3])(Model *self, CrusherBlastWork *state);
void UpdateCrusherBlast(Model *self);

#endif
