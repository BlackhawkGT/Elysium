#include "cutscene_battle_effect.h"
#include "state_tables.h"

/* 0x800F6258 in DAT/ST03T.BIN */
TrailStyle g_cutsceneBattleEffectSmokePuffStyles[2] = {
    { -640, -512, 512, 16 },
    { -24, -16, 48, 4 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_cutscene_battle_effect_2_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_cutsceneBattleEffectSmokePuffStyles, sizeof(g_cutsceneBattleEffectSmokePuffStyles)},
    {"DAT/ST3901T.BIN", (void *)&g_cutsceneBattleEffectSmokePuffStyles, sizeof(g_cutsceneBattleEffectSmokePuffStyles)},
    {"DAT/ST39T.BIN", (void *)&g_cutsceneBattleEffectSmokePuffStyles, sizeof(g_cutsceneBattleEffectSmokePuffStyles)},
    {"DAT/ST3AT.BIN", (void *)&g_cutsceneBattleEffectSmokePuffStyles, sizeof(g_cutsceneBattleEffectSmokePuffStyles)},
    {0},
};
