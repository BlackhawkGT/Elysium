#ifndef MML2_MANDA_RUINS_EVENT_0F_H
#define MML2_MANDA_RUINS_EVENT_0F_H

#include "event_scene.h"
#include "struct_copies.h"

void SpawnEffectRing(EventScene *scene);

extern PaddedShortVector g_mandaRuinsEvent0FRingCenter;

void MandaRuinsEvent0F_ShakeAndWalkPlayerForward(EventScene *scene);
void MandaRuinsEvent0F_ShowPlayerAndChangeStage(EventScene *scene);

#endif
