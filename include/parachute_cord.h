#ifndef MML2_PARACHUTE_CORD_H
#define MML2_PARACHUTE_CORD_H

#include "scalar_types.h"

struct Unit;
struct ParachuteCordData;

void ParachuteCord_DrawEachFrame(struct Unit *self, struct ParachuteCordData *cord);

#endif
