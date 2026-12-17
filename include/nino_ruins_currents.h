#ifndef MML2_NINO_RUINS_CURRENTS_H
#define MML2_NINO_RUINS_CURRENTS_H

#include "stage_data.h"

typedef struct NinoRuinsCurrentData {
    int16_t timer;
    int16_t bubbleFrames;
    int16_t bubbleIndex;
    int16_t soundTimer;
} NinoRuinsCurrentData;

#define NINO_RUINS_CURRENT_DATA(entity) ((NinoRuinsCurrentData *)&(entity)->data)

extern BubblePlacement *g_ninoRuinsCUnderwaterBubblePlacements[16];
extern signed char g_ninoRuinsCUnderwaterBubblePlacementCounts[16];

void SpawnUnderwaterBubblesAt(BubblePlacement *placement, signed char thrown);
void RunNinoRuinsCCurrentsAndBubbles(SmallEntity *self);

#endif
