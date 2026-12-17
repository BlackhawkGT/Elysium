#ifndef MML2_STORM_LIGHTNING_STATES_H
#define MML2_STORM_LIGHTNING_STATES_H

#include "entity.h"
#include "storm_lightning_work.h"

typedef void (*StormLightningFunc)(Model *self, StormLightningWork *data);

extern StormLightningFunc g_stormLightningStates[2];
extern StormLightningFunc g_stormLightningVariants[3];

void UpdateStormLightning(Model *self);
void StormLightning_RunVariant(Model *self, StormLightningWork *data);

#endif
