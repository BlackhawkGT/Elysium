#ifndef MML2_CRUSHER_BLAST_FUNCTIONS_H
#define MML2_CRUSHER_BLAST_FUNCTIONS_H

#include "crusher_blast_work.h"
#include "entity.h"

void CrusherBlast_TestHits(Model *self, CrusherBlastWork *blast);
void DrawCrusherBlastRing(Model *self, CrusherBlastWork *blast);
void DrawCrusherBlastSprite(Model *self, CrusherBlastWork *data);
void DrawCrusherBlastMesh(Model *self, CrusherBlastWork *data);

#endif
