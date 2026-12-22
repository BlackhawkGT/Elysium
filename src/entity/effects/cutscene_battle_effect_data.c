#include "cutscene_battle_chain.h"
#include "cutscene_battle_effect.h"
#include "cutscene_battle_effect_rising_cloud_streak.h"
#include "entity_pool_updates.h"
#include "scalar_types.h"
#include "state_tables.h"

void CutsceneBattleEffect_SpawnExplosionTrail(Unit *self);
void CutsceneBattleEffect_DriftingPuffs(Unit *self);
void CutsceneBattleEffect_FlickeringGlow(Unit *self);
void CutsceneBattleEffect_FallingDebris(Unit *self);
void CutsceneBattleEffect_EngineExhaust(Unit *self);
void CutsceneBattleEffect_CloudStreak(Unit *self);
void CutsceneBattleEffect_RisingCloudStreak(Unit *self);
void CutsceneBattleEffect_GunShot(Unit *self);
void CutsceneBattleEffect_ChargeGlow(Unit *self);
void CutsceneBattleEffect_BeamShot(Unit *self);
void CutsceneBattleEffect_SmokePuff(Unit *self);
void CutsceneBattleEffect_ExpandingFlash(Unit *self);

/* 0x800EDBB0 in DAT/ST39T.BIN */
UnitFunc g_cutsceneBattleEffectVariants[12] = {
    CutsceneBattleEffect_SpawnExplosionTrail, CutsceneBattleEffect_DriftingPuffs,
    CutsceneBattleEffect_FlickeringGlow,      CutsceneBattleEffect_FallingDebris,
    CutsceneBattleEffect_EngineExhaust,       CutsceneBattleEffect_CloudStreak,
    CutsceneBattleEffect_RisingCloudStreak,   CutsceneBattleEffect_GunShot,
    CutsceneBattleEffect_ChargeGlow,          CutsceneBattleEffect_BeamShot,
    CutsceneBattleEffect_SmokePuff,           CutsceneBattleEffect_ExpandingFlash,
};

/* 0x800F6258 in DAT/ST03T.BIN */
TrailStyle g_cutsceneBattleEffectSmokePuffStyles[2] = {
    { -640, -512, 512, 16 },
    { -24, -16, 48, 4 },
};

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

/* 0x800F61FC in DAT/ST03T.BIN */
uint32_t g_cutsceneBattleEffectEngineExhaustFrameUVs[4] = {
    0,
    32,
    64,
    32,
};
