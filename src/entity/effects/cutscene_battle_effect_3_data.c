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
