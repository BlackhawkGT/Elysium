#ifndef MML2_ENTITY_MODEL_PARTS_H
#define MML2_ENTITY_MODEL_PARTS_H

#include "model_part_group.h"

extern ModelPartGroup g_modelPartGroups[32];

struct Actor;
int ReserveModelPartGroups(struct Actor *object, int count);
void *GetModelPartGroup(void *object, int ordinal);
int FindModelPartGroup(struct Actor *object, int packedIndex);
void *GetModelPartMatrix(void *object, int packedIndex);
PartPosition *GetModelPartPosition(void *object, int packedIndex);

#endif
