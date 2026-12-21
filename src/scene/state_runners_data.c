#include "scene_event_steps.h"
#include "game_functions.h"
#include "sera_black_hole_steps.h"
#include "state_tables.h"
#include "common_entity_dispatchers.h"
#include "drill_bon_bomb_tether.h"
#include "galgalfummi_arena_controller.h"
#include "nino_ruins_b_ambush.h"
#include "nino_ruins_bubbles.h"
#include "nino_ruins_currents.h"
#include "saul_kada_group_triggers.h"
#include "scene_resource_allocators.h"
#include "short_entity_states.h"

void StartDoorScene2(EventScene *scene);
void RunEventSceneTimeline(EventScene *scene);
void FinishDoorScene2(EventScene *scene);
void RunSaulKadaRuinsEGroupTrigger(SmallEntity *self);
void RunSaulKadaRuinsBGroupTrigger(SmallEntity *self);

/* 0x800EFC3C in DAT/ST1AT.BIN (US 0x800EFF48) */
EventSceneStepFunc g_doorScene2Steps[3] = {
    StartDoorScene2,
    RunEventSceneTimeline,
    FinishDoorScene2,
};

void CandleFlame_Yosyonke_DrawFlame(Unit *self);
void SeraBlackHole_SpawnPeriodically(Unit *self);
void DrawSeraBlackHole(Unit *hole);

/* 0x800EFDD0 in DAT/ST0AT.BIN */
UnitFunc g_candleFlameYosyonkeVariants[] = {
    CandleFlame_Yosyonke_DrawFlame,
    DoNothing,
};

/* 0x801014C8 in DAT/ST5CT.BIN */
UnitFunc g_seraBlackHoleSteps[] = {
    SeraBlackHole_SpawnPeriodically,
    DrawSeraBlackHole,
    DrawSeraBlackHole,
};

void SpawnNinoRuinsBEntities(SmallEntity *spawner);
void SpawnNinoRuinsCEntities(SmallEntity *spawner);
void MammooSpawner_SpawnOnTimer(SmallEntity *self);
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow(Unit *state);
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash(Unit *state);
void GemeinschaftGlydeCarGlow_CalincaTundraB_InitSteadyGlow(Unit *unit);
void GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow(Unit *self);
void GemeinschaftGlydeCarGlow_CalincaTundraB_InitFlash(Unit *unit);
void GemeinschaftGlydeCarGlow_CalincaTundraB_GrowPulseAndShrinkFlash(Unit *self);
void SpawnNinoRuinsDEntities(SmallEntity *spawner);
void InitializeKimotomaESpawner(SmallEntity *self);
void KimotomaE_RunSpawnerKind(SmallEntity *self);
void KimotomaE_RunSpawnerKind_SpawnGlowWallsInTurn(SmallEntity *spawner);
void KimotomaE_RunSpawnerKind_OpenCellWhenSteppedOnOrHit(SmallEntity *spawner);
void SaulKadaRuinsBFlame_Init(Unit *self);
void SaulKadaRuinsBFlame_Animate(Unit *self);
void SaulKadaRuinsLavaSmoke_SpawnAroundPlayer(SmallEntity *self);
void SaulKadaRuinsLavaSmoke_SaulKadaRuinsB_SpawnAroundPlayer(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);
void AttachedGlow_Init(Unit *unit);
void AttachedGlow_RunVariant(Unit *unit);
void SeraBlackHole_Init(Unit *self);
void GalgalfummiArenaController_SpawnBossAndOtomarns(SmallEntity *self);
void GalgalfummiArenaController_SpawnEnemiesUntilCleared(SmallEntity *self);
void MandaRuinsUnit_DrawSwayingRibbon(Unit *self);
void GrayParticleBurst_Init(SmallEntity *self);
void GrayParticleBurst_FadeAndDraw(SmallEntity *self);
void BolaShotSpinTrail_Init(SmallEntity *self);
void BolaShotSpinTrail_DrawAndFade(SmallEntity *self);
void MirumijeeAmbushSpawner_Init(SmallEntity *self);
void MirumijeeAmbushSpawner_SpawnActorByPlayerAngle(SmallEntity *self);

/* 0x800FB618 in DAT/ST26T.BIN */
SmallEntityFunc g_saulKadaRuinsASpawnSteps[] = {
    SaulKadaRuinsA_StartGroup8Or9ByX,
    SaulKadaRuinsA_RunSpawnStep_SpawnWojigaironOnEntry,
    DoNothing,
};

/* 0x800FB63C in DAT/ST26T.BIN */
SmallEntityFunc g_saulKadaRuinsASpawnerVariants[] = {
    SpawnTriggerGroup0Once,
    SaulKadaRuins_SpawnGroup3Once,
    SpawnTriggerGroup5Once,
    SaulKadaRuinsA_StartGroup6Or7ByX,
};

/* 0x800FBB34 in DAT/ST36T.BIN */
SmallEntityFunc g_ninoRuinsBEnvironmentStates[] = {
    SpawnNinoRuinsBEntities,
    RunNinoRuinsBBubblesAndAmbush,
};

/* 0x800FCB40 in DAT/ST37T.BIN */
SmallEntityFunc g_ninoRuinsCEnvironmentStates[] = {
    SpawnNinoRuinsCEntities,
    RunNinoRuinsCCurrentsAndBubbles,
};

/* 0x800FCECC in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
SmallEntityFunc g_mammooSpawnerStates[] = {
    MammooSpawner_Init,
    MammooSpawner_SpawnOnTimer,
};

/* 0x800FDB7C in DAT/ST0E01T.BIN */
UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBVariants[] = {
    GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow,
    GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash,
};

/* 0x800FDB84 in DAT/ST0E01T.BIN */
UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[] = {
    GemeinschaftGlydeCarGlow_CalincaTundraB_InitSteadyGlow,
    GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow,
    DespawnUnit,
};

/* 0x800FDB90 in DAT/ST0E01T.BIN */
UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates[] = {
    GemeinschaftGlydeCarGlow_CalincaTundraB_InitFlash,
    GemeinschaftGlydeCarGlow_CalincaTundraB_GrowPulseAndShrinkFlash,
    DespawnUnit,
};

/* 0x800FE82C in DAT/ST38T.BIN */
SmallEntityFunc g_ninoRuinsDEnvironmentStates[] = {
    SpawnNinoRuinsDEntities,
    RunNinoRuinsDBubbles,
};

/* 0x800FEDE0 in DAT/ST3BT.BIN */
SmallEntityFunc g_kimotomaESpawnerStates[] = {
    InitializeKimotomaESpawner,
    KimotomaE_RunSpawnerKind,
};

/* 0x800FEDE8 in DAT/ST3BT.BIN */
SmallEntityFunc g_kimotomaESpawnerVariants[] = {
    KimotomaE_RunSpawnerKind_SpawnGlowWallsInTurn,
    KimotomaE_RunSpawnerKind_OpenCellWhenSteppedOnOrHit,
};

/* 0x80100F6C in DAT/ST27T.BIN */
UnitFunc g_saulKadaRuinsBFlameStates[] = {
    SaulKadaRuinsBFlame_Init,
    SaulKadaRuinsBFlame_Animate,
    DespawnUnit,
};

/* 0x80100F90 in DAT/ST27T.BIN */
SmallEntityFunc g_saulKadaRuinsBSpawnerVariants[] = {
    SpawnTriggerGroup0Once,
    SaulKadaRuinsB_SpawnGroup1Once,
    SaulKadaRuins_SpawnGroup3Once,
};

/* 0x80100FA8 in DAT/ST27T.BIN */
SmallEntityFunc g_saulKadaRuinsLavaSmokeStates[] = {
    SaulKadaRuinsLavaSmoke_Init,
    SaulKadaRuinsLavaSmoke_SpawnAroundPlayer,
    DespawnSmallEntity,
};

SmallEntityFunc g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[] = {
    SaulKadaRuinsLavaSmoke_Init,
    SaulKadaRuinsLavaSmoke_SaulKadaRuinsB_SpawnAroundPlayer,
    DespawnSmallEntity,
};

/* 0x801012DC in DAT/ST0FT.BIN */
UnitFunc g_attachedGlowStates[] = {
    AttachedGlow_Init,
    AttachedGlow_RunVariant,
    DespawnUnit,
};

/* 0x801014BC in DAT/ST5CT.BIN */
UnitFunc g_seraBlackHoleStates[] = {
    SeraBlackHole_Init,
    SeraBlackHole_RunStep,
    DespawnUnit,
};

/* 0x80106F28 in DAT/ST14T.BIN and DAT/ST43T.BIN */
SmallEntityFunc g_galgalfummiArenaControllerStates[] = {
    GalgalfummiArenaController_SpawnBossAndOtomarns,
    GalgalfummiArenaController_SpawnEnemiesUntilCleared,
    GalgalfummiArenaController_RemoveWhenIdle,
};

/* 0x8010822C in DAT/ST12T.BIN and DAT/ST13T.BIN */
UnitFunc g_mandaRuinsRibbonVariants[] = {
    MandaRuinsUnit_DrawSwayingRibbon,
};

/* 0x8010832C in DAT/ST12T.BIN */
SmallEntityFunc g_grayParticleBurstStates[] = {
    GrayParticleBurst_Init,
    GrayParticleBurst_FadeAndDraw,
};

/* 0x80108354 in DAT/ST12T.BIN and DAT/ST13T.BIN */
SmallEntityFunc g_bolaShotSpinTrailStates[] = {
    BolaShotSpinTrail_Init,
    BolaShotSpinTrail_DrawAndFade,
};

/* 0x8010835C in DAT/ST12T.BIN */
SmallEntityFunc g_mirumijeeAmbushSpawnerStates[] = {
    MirumijeeAmbushSpawner_Init,
    MirumijeeAmbushSpawner_SpawnActorByPlayerAngle,
    DespawnSmallEntity,
};

void DrillBonBombTether_SaulKadaRuinsC_Init(Unit *unit);
void DrillBonBombTether_SaulKadaRuinsC_DrawWhileAttached(Unit *unit);
void BalKaccheAreaTrigger_Init(SmallEntity *self);
void BalKaccheAreaTrigger_WatchCellArea(SmallEntity *self);

/* 0x8010736C in DAT/ST28T.BIN and DAT/ST55T.BIN */
SmallEntityFunc g_stageSmallEntityStates[] = {
    BalKaccheAreaTrigger_Init,
    BalKaccheAreaTrigger_WatchCellArea,
    DespawnSmallEntity,
};

void InitializeSaulKadaRuinsEGroupTrigger(SmallEntity *trigger);
void SaulKadaRuinsE_RunSpawnerKind(SmallEntity *self);
void InitializeSaulKadaRuinsBGroupTrigger(SmallEntity *trigger);
void SaulKadaRuinsB_RunSpawnerKind(SmallEntity *self);

/* 0x800FB44C in DAT/ST34T.BIN */
SmallEntityFunc g_saulKadaRuinsEGroupTriggerStates[] = {
    InitializeSaulKadaRuinsEGroupTrigger,
    RunSaulKadaRuinsEGroupTrigger,
    SaulKadaRuinsE_RunSpawnerKind,
};

/* 0x80100F78 in DAT/ST27T.BIN */
SmallEntityFunc g_saulKadaRuinsBGroupTriggerStates[] = {
    InitializeSaulKadaRuinsBGroupTrigger,
    RunSaulKadaRuinsBGroupTrigger,
    SaulKadaRuinsB_RunSpawnerKind,
};

void ResetSpawnerAndStart(SmallEntity *spawner);
void MotherZoneC_RunSpawnerKind(SmallEntity *self);

/* 0x800F268C */
SmallEntityFunc g_motherZoneCFadeTriggerStates[] = {
    ResetSpawnerAndStart,
    MotherZoneC_RunSpawnerKind,
};

void RippleWeaponEffect_DrawShockwaveRipple(Unit *self);
void RippleWeaponEffect_DrawPulsingGlow(Unit *self);
void RippleWeaponEffect_DrawSparkBurst(Unit *self);

/* 0x80107BD0 */
UnitFunc g_rippleWeaponEffectVariants[] = {
    RippleWeaponEffect_DrawShockwaveRipple,
    RippleWeaponEffect_DrawPulsingGlow,
    RippleWeaponEffect_DrawSparkBurst,
};

void StartEventScene14(EventScene *scene);
void RunSkippableEventTimeline(EventScene *scene);
void FinishEventAfterAreaChange(EventScene *scene);

/* 0x800F1610 in DAT/ST0BT.BIN */
EventSceneStepFunc g_eventScene14Steps[] = {
    StartEventScene14,
    RunSkippableEventTimeline,
    FinishEventAfterAreaChange,
};

void KimotomaC_ExplodeWhenPieceBroken(SmallEntity *spawner);

/* 0x800F41BC */
SmallEntityFunc g_kimotomaCSpawnerVariants[] = {
    DoNothing,
    KimotomaC_ExplodeWhenPieceBroken,
};

void ElysiumLightEffect_DrawPulsingLight(Unit *self);
void SeraTeleportLight(Unit *self);
void ElysiumLightEffect_DrawFadingSparkLine(Unit *self);

/* 0x800FE4D8 in DAT/ST40T.BIN */
UnitFunc g_elysiumLightEffectVariants[] = {
    ElysiumLightEffect_DrawPulsingLight,
    DoNothing,
    SeraTeleportLight,
    ElysiumLightEffect_DrawFadingSparkLine,
};

void DespawnUnit2(Unit *unit);

/* 0x80107170 */
UnitFunc g_drillBonBombTetherSaulKadaRuinsCStates[3] = {
    DrillBonBombTether_SaulKadaRuinsC_Init,
    DrillBonBombTether_SaulKadaRuinsC_DrawWhileAttached,
    DespawnUnit2,
};
