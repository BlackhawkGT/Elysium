#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F61FC in DAT/ST03T.BIN */
uint32_t g_cutsceneBattleEffectEngineExhaustFrameUVs[4] = {
    0,
    32,
    64,
    32,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_cutscene_battle_effect_6_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_cutsceneBattleEffectEngineExhaustFrameUVs, sizeof(g_cutsceneBattleEffectEngineExhaustFrameUVs)},
    {"DAT/ST3901T.BIN", (void *)&g_cutsceneBattleEffectEngineExhaustFrameUVs, sizeof(g_cutsceneBattleEffectEngineExhaustFrameUVs)},
    {"DAT/ST39T.BIN", (void *)&g_cutsceneBattleEffectEngineExhaustFrameUVs, sizeof(g_cutsceneBattleEffectEngineExhaustFrameUVs)},
    {"DAT/ST3AT.BIN", (void *)&g_cutsceneBattleEffectEngineExhaustFrameUVs, sizeof(g_cutsceneBattleEffectEngineExhaustFrameUVs)},
    {0},
};
