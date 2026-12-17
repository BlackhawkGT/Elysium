#ifndef MML2_KLAYMOOR_CALLS_H
#define MML2_KLAYMOOR_CALLS_H

#include "scalar_types.h"

struct Actor;
struct KlaymoorVariant4Data;

void Klaymoor_TestLinkedEntityPaths(struct Actor *self);
uint32_t Klaymoor_SetModelPartShades(struct Actor *self, struct KlaymoorVariant4Data *data);

#endif
