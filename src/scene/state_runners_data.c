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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_state_runners_data[] = {
    {"DAT/ST0AT.BIN", (void *)&g_candleFlameYosyonkeVariants, sizeof(g_candleFlameYosyonkeVariants)},
    {"DAT/ST0BT.BIN", (void *)&g_candleFlameYosyonkeVariants, sizeof(g_candleFlameYosyonkeVariants)},
    {"DAT/ST0BT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST0CT.BIN", (void *)&g_candleFlameYosyonkeVariants, sizeof(g_candleFlameYosyonkeVariants)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBVariants, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBVariants)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBVariants, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBVariants)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftGlydeCarGlowCalincaTundraBVariants, sizeof(g_gemeinschaftGlydeCarGlowCalincaTundraBVariants)},
    {"DAT/ST0FT.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST12T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST12T.BIN", (void *)&g_bolaShotSpinTrailStates, sizeof(g_bolaShotSpinTrailStates)},
    {"DAT/ST12T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST12T.BIN", (void *)&g_grayParticleBurstStates, sizeof(g_grayParticleBurstStates)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRibbonVariants, sizeof(g_mandaRuinsRibbonVariants)},
    {"DAT/ST12T.BIN", (void *)&g_mirumijeeAmbushSpawnerStates, sizeof(g_mirumijeeAmbushSpawnerStates)},
    {"DAT/ST13T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST13T.BIN", (void *)&g_bolaShotSpinTrailStates, sizeof(g_bolaShotSpinTrailStates)},
    {"DAT/ST13T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRibbonVariants, sizeof(g_mandaRuinsRibbonVariants)},
    {"DAT/ST14T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST14T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiArenaControllerStates, sizeof(g_galgalfummiArenaControllerStates)},
    {"DAT/ST16T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST1703T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST1704T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST1706T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST17T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST1802T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1802T.BIN", (void *)&g_rippleWeaponEffectVariants, sizeof(g_rippleWeaponEffectVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1804T.BIN", (void *)&g_rippleWeaponEffectVariants, sizeof(g_rippleWeaponEffectVariants)},
    {"DAT/ST18T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST18T.BIN", (void *)&g_rippleWeaponEffectVariants, sizeof(g_rippleWeaponEffectVariants)},
    {"DAT/ST1902T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST1902T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST19T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST19T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1A01T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1AT.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1B01T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1BT.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST1D01T.BIN", (void *)&g_mammooSpawnerStates, sizeof(g_mammooSpawnerStates)},
    {"DAT/ST1DT.BIN", (void *)&g_mammooSpawnerStates, sizeof(g_mammooSpawnerStates)},
    {"DAT/ST21T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST22T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST24T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST26T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST26T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnSteps, sizeof(g_saulKadaRuinsASpawnSteps)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnerVariants, sizeof(g_saulKadaRuinsASpawnerVariants)},
    {"DAT/ST27T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBFlameStates, sizeof(g_saulKadaRuinsBFlameStates)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBGroupTriggerStates, sizeof(g_saulKadaRuinsBGroupTriggerStates)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates, sizeof(g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBSpawnerVariants, sizeof(g_saulKadaRuinsBSpawnerVariants)},
    {"DAT/ST28T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonBombTetherSaulKadaRuinsCStates, sizeof(g_drillBonBombTetherSaulKadaRuinsCStates)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsLavaSmokeStates, sizeof(g_saulKadaRuinsLavaSmokeStates)},
    {"DAT/ST28T.BIN", (void *)&g_stageSmallEntityStates, sizeof(g_stageSmallEntityStates)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaCSpawnerVariants, sizeof(g_kimotomaCSpawnerVariants)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST2FT.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST2FT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsLavaSmokeStates, sizeof(g_saulKadaRuinsLavaSmokeStates)},
    {"DAT/ST33T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsLavaSmokeStates, sizeof(g_saulKadaRuinsLavaSmokeStates)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates, sizeof(g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsEGroupTriggerStates, sizeof(g_saulKadaRuinsEGroupTriggerStates)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST36T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST36T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsBEnvironmentStates, sizeof(g_ninoRuinsBEnvironmentStates)},
    {"DAT/ST37T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsCEnvironmentStates, sizeof(g_ninoRuinsCEnvironmentStates)},
    {"DAT/ST38T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST38T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST38T.BIN", (void *)&g_grayParticleBurstStates, sizeof(g_grayParticleBurstStates)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsDEnvironmentStates, sizeof(g_ninoRuinsDEnvironmentStates)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaESpawnerStates, sizeof(g_kimotomaESpawnerStates)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaESpawnerVariants, sizeof(g_kimotomaESpawnerVariants)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST3DT.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST3ET.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST3FT.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST40T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST40T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST40T.BIN", (void *)&g_elysiumLightEffectVariants, sizeof(g_elysiumLightEffectVariants)},
    {"DAT/ST40T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST41T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST41T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST42T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST42T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST43T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST43T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiArenaControllerStates, sizeof(g_galgalfummiArenaControllerStates)},
    {"DAT/ST44T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST45T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST45T.BIN", (void *)&g_motherZoneCFadeTriggerStates, sizeof(g_motherZoneCFadeTriggerStates)},
    {"DAT/ST47T.BIN", (void *)&g_candleFlameYosyonkeVariants, sizeof(g_candleFlameYosyonkeVariants)},
    {"DAT/ST48T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST48T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST4CT.BIN", (void *)&g_elysiumLightEffectVariants, sizeof(g_elysiumLightEffectVariants)},
    {"DAT/ST4CT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST4CT.BIN", (void *)&g_grayParticleBurstStates, sizeof(g_grayParticleBurstStates)},
    {"DAT/ST4DT.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST4DT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST4DT.BIN", (void *)&g_mirumijeeAmbushSpawnerStates, sizeof(g_mirumijeeAmbushSpawnerStates)},
    {"DAT/ST4ET.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST4ET.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST4ET.BIN", (void *)&g_mirumijeeAmbushSpawnerStates, sizeof(g_mirumijeeAmbushSpawnerStates)},
    {"DAT/ST4FT.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST4FT.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST50T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST50T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST51T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST51T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST55T.BIN", (void *)&g_attachedGlowStates, sizeof(g_attachedGlowStates)},
    {"DAT/ST55T.BIN", (void *)&g_stageSmallEntityStates, sizeof(g_stageSmallEntityStates)},
    {"DAT/ST56T.BIN", (void *)&g_doorScene2Steps, sizeof(g_doorScene2Steps)},
    {"DAT/ST56T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST58T.BIN", (void *)&g_eventScene14Steps, sizeof(g_eventScene14Steps)},
    {"DAT/ST5CT.BIN", (void *)&g_seraBlackHoleStates, sizeof(g_seraBlackHoleStates)},
    {"DAT/ST5CT.BIN", (void *)&g_seraBlackHoleSteps, sizeof(g_seraBlackHoleSteps)},
    {0},
};
