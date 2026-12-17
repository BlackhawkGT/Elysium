#include "cutscene_battle_chain.h"
#include "state_tables.h"

/* 0x800F620C in DAT/ST03T.BIN */
ChainSpacing g_cutsceneBattleEffectCloudStreakStyles[4] = {
    { -3072, 0, 2160, 216 },
    { -1536, 0, 250, 25 },
    { -1024, 0, 250, 25 },
    { -1536, 0, 598, 60 },
};

/* 0x800F622C in DAT/ST03T.BIN */
int g_cutsceneBattleEffectCloudStreakFrameUVs[4] = {
    0,
    48,
    96,
    48,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_cutscene_battle_effect_3_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_cutsceneBattleEffectCloudStreakFrameUVs, sizeof(g_cutsceneBattleEffectCloudStreakFrameUVs)},
    {"DAT/ST03T.BIN", (void *)&g_cutsceneBattleEffectCloudStreakStyles, sizeof(g_cutsceneBattleEffectCloudStreakStyles)},
    {"DAT/ST3901T.BIN", (void *)&g_cutsceneBattleEffectCloudStreakFrameUVs, sizeof(g_cutsceneBattleEffectCloudStreakFrameUVs)},
    {"DAT/ST3901T.BIN", (void *)&g_cutsceneBattleEffectCloudStreakStyles, sizeof(g_cutsceneBattleEffectCloudStreakStyles)},
    {"DAT/ST39T.BIN", (void *)&g_cutsceneBattleEffectCloudStreakFrameUVs, sizeof(g_cutsceneBattleEffectCloudStreakFrameUVs)},
    {"DAT/ST39T.BIN", (void *)&g_cutsceneBattleEffectCloudStreakStyles, sizeof(g_cutsceneBattleEffectCloudStreakStyles)},
    {"DAT/ST3AT.BIN", (void *)&g_cutsceneBattleEffectCloudStreakFrameUVs, sizeof(g_cutsceneBattleEffectCloudStreakFrameUVs)},
    {"DAT/ST3AT.BIN", (void *)&g_cutsceneBattleEffectCloudStreakStyles, sizeof(g_cutsceneBattleEffectCloudStreakStyles)},
    {0},
};
