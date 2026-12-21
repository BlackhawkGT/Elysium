#include "state_tables.h"
#include "storm_lightning_states.h"

void StormLightning_Init(Model *self, StormLightningWork *data);
void StormLightning_SpawnBolts(Model *self, StormLightningWork *data);
void StormLightning_SpawnBoltsAndFlash(Model *self, StormLightningWork *data);
void StormLightning_DrawBolt(Model *self, StormLightningWork *data);

/* 0x800F14DC in DAT/ST02T.BIN */
StormLightningFunc g_stormLightningStates[] = {
    StormLightning_Init,
    StormLightning_RunVariant,
};

/* 0x800F14E4 in DAT/ST02T.BIN */
StormLightningFunc g_stormLightningVariants[] = {
    StormLightning_SpawnBolts,
    StormLightning_SpawnBoltsAndFlash,
    StormLightning_DrawBolt,
};
