#include "effect_functions.h"
#include "entity.h"
#include "player_status_trail_work.h"

void SeraBeamFloorSparks_Init(Model *self, struct SeraParticleWork *data);
void SeraBeamFloorSparks_DrawUntilDone(Model *self, struct SeraParticleWork *data);

/* 0x80101260 */
SeraParticleFunc g_seraBeamFloorSparksStates[] = {
    SeraBeamFloorSparks_Init,
    SeraBeamFloorSparks_DrawUntilDone,
};
