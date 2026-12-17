#ifndef MML2_CUTSCENE_BATTLE_CHAIN_H
#define MML2_CUTSCENE_BATTLE_CHAIN_H

#include "struct_copies.h"

typedef struct ChainSpacing {
    short speed, b, spacing, spacingStep;
} ChainSpacing;

typedef ShortVector ChainPoint;
typedef PaddedShortVector PaddedPoint;

extern ChainSpacing g_cutsceneBattleEffectCloudStreakStyles[4];
extern int g_cutsceneBattleEffectCloudStreakFrameUVs[4];

#endif
