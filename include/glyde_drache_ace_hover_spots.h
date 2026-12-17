#ifndef MML2_GLYDE_DRACHE_ACE_HOVER_SPOTS_H
#define MML2_GLYDE_DRACHE_ACE_HOVER_SPOTS_H
#include "scalar_types.h"
struct Model;
extern int16_t g_dracheAceHoverSpots[10];
extern signed char g_dracheAceTakenSpotCount;
extern uint8_t g_dracheAceTakenSpots;
void SpawnEightRisingSmokeOnFloor(struct Model *self);
void GlydeDracheAce_Variant3_TakeOffFromSpot(struct Model *self);
#endif
