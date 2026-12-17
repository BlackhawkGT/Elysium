#ifndef MML2_NINO_RUINS_BUBBLES_H
#define MML2_NINO_RUINS_BUBBLES_H

#include "entity.h"
#include "stage_data.h"

extern BubblePlacement *g_ninoRuinsDUnderwaterBubblePlacements[13];
extern signed char g_ninoRuinsDUnderwaterBubblePlacementCounts[16];

void RunNinoRuinsDBubbles(SmallEntity *self);
void SpawnUnderwaterBubblesFromPlacement(BubblePlacement *placement);

#endif
