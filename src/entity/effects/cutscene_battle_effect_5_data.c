#include "cutscene_battle_effect_rising_cloud_streak.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F623C in DAT/ST03T.BIN */
BattleEffectStyle g_cutsceneBattleEffectRisingCloudStreakStyles[1] = {
    { -1536, 0, 598, 60, 3394, 339 },
};

/* 0x800F6248 in DAT/ST03T.BIN */
uint32_t g_cutsceneBattleEffectRisingCloudStreakFrameUVs[4] = {
    0,
    48,
    96,
    48,
};
