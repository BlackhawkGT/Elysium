#include "entity_pool_updates.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_cutscene_battle_effect_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_cutsceneBattleEffectVariants, sizeof(g_cutsceneBattleEffectVariants)},
    {"DAT/ST3901T.BIN", (void *)&g_cutsceneBattleEffectVariants, sizeof(g_cutsceneBattleEffectVariants)},
    {"DAT/ST39T.BIN", (void *)&g_cutsceneBattleEffectVariants, sizeof(g_cutsceneBattleEffectVariants)},
    {"DAT/ST3AT.BIN", (void *)&g_cutsceneBattleEffectVariants, sizeof(g_cutsceneBattleEffectVariants)},
    {0},
};
