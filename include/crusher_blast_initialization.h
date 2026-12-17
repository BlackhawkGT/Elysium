#ifndef MML2_CRUSHER_BLAST_INITIALIZATION_H
#define MML2_CRUSHER_BLAST_INITIALIZATION_H

#include "collision_shape.h"
#include "crusher_blast_work.h"
#include "entity.h"

extern CollisionShape g_crusherBlastBox;
void CrusherBlast_Init(Model *self, CrusherBlastWork *blast);
void CrusherBlast_WaitToDetonate(Model *self, CrusherBlastWork *blast);

#endif
