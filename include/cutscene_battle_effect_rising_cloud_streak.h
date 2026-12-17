#ifndef MML2_CUTSCENE_BATTLE_EFFECT_RISING_CLOUD_STREAK_H
#define MML2_CUTSCENE_BATTLE_EFFECT_RISING_CLOUD_STREAK_H

#include "scalar_types.h"

typedef struct BattleEffectStyle {
    short speed;
    short _02;
    short size;
    short sizeStep;
    short segmentStep;
    short segmentStepChange;
} BattleEffectStyle;

extern BattleEffectStyle g_cutsceneBattleEffectRisingCloudStreakStyles[];
extern uint32_t g_cutsceneBattleEffectRisingCloudStreakFrameUVs[4];

#endif
