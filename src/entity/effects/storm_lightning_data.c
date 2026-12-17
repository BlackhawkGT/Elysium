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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_storm_lightning_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_stormLightningStates, sizeof(g_stormLightningStates)},
    {"DAT/ST02T.BIN", (void *)&g_stormLightningVariants, sizeof(g_stormLightningVariants)},
    {"DAT/ST03T.BIN", (void *)&g_stormLightningStates, sizeof(g_stormLightningStates)},
    {"DAT/ST03T.BIN", (void *)&g_stormLightningVariants, sizeof(g_stormLightningVariants)},
    {"DAT/ST3AT.BIN", (void *)&g_stormLightningStates, sizeof(g_stormLightningStates)},
    {"DAT/ST3AT.BIN", (void *)&g_stormLightningVariants, sizeof(g_stormLightningVariants)},
    {0},
};
