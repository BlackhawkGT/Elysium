#include "effect_functions.h"
#include "entity_variant_dispatch.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "sera_missile_glow_work.h"
#include "stage_tables.h"
#include "state_tables.h"

void BlitzkriegShockwave_Init(Model *self);
void BlitzkriegShockwave_InitShortWave(Model *self);
void BlitzkriegShockwave_InitLongWave(Model *self);
void BlitzkriegShockwave_PlayLongWave(Model *self);

/* 0x80101434 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegShockwaveSpawnerStates[] = {
    BlitzkriegShockwave_Init,
    BlitzkriegShockwave_RunVariant,
    RemoveModelState,
};

/* 0x80101440 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegShockwaveShortWaveStates[] = {
    BlitzkriegShockwave_InitShortWave,
    BlitzkriegShockwave_PlayShortWave,
    RemoveModelState,
};

/* 0x8010144C in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegShockwaveLongWaveStates[] = {
    BlitzkriegShockwave_InitLongWave,
    BlitzkriegShockwave_PlayLongWave,
    RemoveModelState,
};

/* 0x80101458 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
ModelFunc *g_blitzkriegShockwaveStatesByKind[3] = {
    g_blitzkriegShockwaveSpawnerStates,
    g_blitzkriegShockwaveShortWaveStates,
    g_blitzkriegShockwaveLongWaveStates,
};

/* 0x8010180C */
int16_t *g_blitzkriegShockwaveData = 0;

void BlitzkriegShockwave_SpawnThreeWaves(Model *self);
void BlitzkriegShockwave_SpawnTwoWaves(Model *self);
void BlitzkriegShockwave_SpawnWavesAndExplosions(Model *self);

/* 0x80101464 */
ModelFunc g_blitzkriegShockwaveVariants[] = {
    BlitzkriegShockwave_SpawnThreeWaves,
    BlitzkriegShockwave_SpawnTwoWaves,
    BlitzkriegShockwave_SpawnWavesAndExplosions,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_blitzkrieg_shockwave_data[] = {
    {"DAT/ST3C01T.BIN", &g_blitzkriegShockwaveData, sizeof(g_blitzkriegShockwaveData)},
    {"DAT/ST3CT.BIN", &g_blitzkriegShockwaveData, sizeof(g_blitzkriegShockwaveData)},
    {0},
};
