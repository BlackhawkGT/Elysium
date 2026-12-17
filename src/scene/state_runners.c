#include "entity_variant_dispatch.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "sera_black_hole_steps.h"
#include "world_functions.h"
#include "effects_small.h"
#include "player_functions.h"
#include "state_tables.h"
#include "units.h"
#include "entity_dispatch.h"
#include "common_entity_dispatchers.h"
#include "effect_functions.h"
#include "reaverbot_functions.h"
#include "scene_event_steps.h"
#include "entity_animation_functions.h"

/* 0x800EB048 */
void UpdateCandleFlame_Yosyonke(Unit *self)
{
    ENTITY_HANDLER(self, g_candleFlameYosyonkeVariants, variant)(self);
}

/* 0x800AFD68 */
void Birdbot_Animate(Actor *self)
{
    StepPrimaryAnimation(self);
}

/* 0x800F35B0 */
void SeraBlackHole_RunStep(Unit *self)
{
    g_seraBlackHoleSteps[self->step](self);
}

extern SmallEntityFunc g_saulKadaRuinsASpawnSteps[];

/* 0x800F69E4 */
void SaulKadaRuinsA_RunSpawnStep(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsASpawnSteps, step)(self);
}

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[];

/* 0x800FAFB0 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow(Unit *self)
{
    g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[self->state](self);
}

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates[];

/* 0x800FB084 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash(Unit *self)
{
    g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates[self->state](self);
}

extern UnitFunc g_attachedGlowStates[];

/* 0x800F67B8 */
void UpdateAttachedGlow(Unit *self)
{
    g_attachedGlowStates[self->state](self);
}

extern UnitFunc g_drillBonBombTetherSaulKadaRuinsCStates[];

/* 0x800FF094 */
void UpdateDrillBonBombTether_SaulKadaRuinsC(Unit *self)
{
    g_drillBonBombTetherSaulKadaRuinsCStates[self->state](self);
}

extern UnitFunc g_icefieldAuroraStates[];

/* 0x800F3C5C */
void UpdateIcefieldAurora(Unit *self)
{
    g_icefieldAuroraStates[self->state](self);
}

extern UnitFunc g_saulKadaRuinsBFlameStates[];

/* 0x800F9BB4 */
void UpdateSaulKadaRuinsBFlame(Unit *self)
{
    g_saulKadaRuinsBFlameStates[self->state](self);
}

extern UnitFunc g_seraBlackHoleStates[];

/* 0x800F34F0 */
void UpdateSeraBlackHole(Unit *self)
{
    g_seraBlackHoleStates[self->state](self);
}

extern SmallEntityFunc g_stageSmallEntityStates[];
extern SmallEntityFunc g_kimotomaCavernsStageSmallEntityStates[];

/* 0x80100A34 */
void UpdateBalKaccheAreaTrigger(SmallEntity *self)
{
    g_stageSmallEntityStates[self->state](self);
}

void UpdateBalKaccheAreaTrigger_KimotomaCaverns(SmallEntity *self)
{
    g_kimotomaCavernsStageSmallEntityStates[self->state](self);
}

extern SmallEntityFunc g_bolaShotSpinTrailStates[];

/* 0x80101270 */
void UpdateBolaShotSpinTrail(SmallEntity *self)
{
    g_bolaShotSpinTrailStates[self->state](self);
}

extern SmallEntityFunc g_drillBonBattleSetupStates[];

/* 0x80052800 */
void UpdateDrillBonBattleSetup(SmallEntity *self)
{
    g_drillBonBattleSetupStates[self->state](self);
}

extern SmallEntityFunc g_galgalfummiArenaControllerStates[];

/* 0x800FFB7C */
void UpdateGalgalfummiArenaController(SmallEntity *self)
{
    g_galgalfummiArenaControllerStates[self->state](self);
}

extern SmallEntityFunc g_grayParticleBurstStates[];

/* 0x80100534 */
void UpdateGrayParticleBurst(SmallEntity *self)
{
    g_grayParticleBurstStates[self->state](self);
}

extern SmallEntityFunc g_kimotomaESpawnerStates[];

/* 0x800F8580 */
void UpdateKimotomaESpawner(SmallEntity *self)
{
    g_kimotomaESpawnerStates[self->state](self);
}

extern SmallEntityFunc g_mammooSpawnerStates[];

/* 0x800F8598 */
void UpdateMammooSpawner(SmallEntity *self)
{
    g_mammooSpawnerStates[self->state](self);
}

extern SmallEntityFunc g_mirumijeeAmbushSpawnerStates[];

/* 0x8010192C */
void UpdateMirumijeeAmbushSpawner(SmallEntity *self)
{
    g_mirumijeeAmbushSpawnerStates[self->state](self);
}

extern SmallEntityFunc g_ninoRuinsBEnvironmentStates[];

/* 0x800F67F4 */
void UpdateNinoRuinsBEnvironment(SmallEntity *self)
{
    g_ninoRuinsBEnvironmentStates[self->state](self);
}

extern SmallEntityFunc g_ninoRuinsCEnvironmentStates[];

/* 0x800F7F3C */
void UpdateNinoRuinsCEnvironment(SmallEntity *self)
{
    g_ninoRuinsCEnvironmentStates[self->state](self);
}

extern SmallEntityFunc g_ninoRuinsDEnvironmentStates[];

/* 0x800F8668 */
void UpdateNinoRuinsDEnvironment(SmallEntity *self)
{
    g_ninoRuinsDEnvironmentStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsLavaSmokeStates[];
extern SmallEntityFunc g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[];

/* 0x800FA118 */
void UpdateSaulKadaRuinsLavaSmoke(SmallEntity *self)
{
    g_saulKadaRuinsLavaSmokeStates[self->state](self);
}

void UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB(SmallEntity *self)
{
    g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[self->state](self);
}

extern SmallEntityFunc g_whiteFlashStates[];

/* 0x800EE430 */
void UpdateWhiteFlash(SmallEntity *self)
{
    g_whiteFlashStates[self->state](self);
}

extern UnitFunc g_cutsceneBattleEffectVariants[];

/* 0x800EF900 */
void UpdateCutsceneBattleEffect(Unit *self)
{
    ENTITY_HANDLER(self, g_cutsceneBattleEffectVariants, variant)(self);
}

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBVariants[];

/* 0x800FAF74 */
void UpdateGemeinschaftGlydeCarGlow_CalincaTundraB(Unit *self)
{
    ENTITY_HANDLER(self, g_gemeinschaftGlydeCarGlowCalincaTundraBVariants, variant)(self);
}

extern UnitFunc g_mandaRuinsRibbonVariants[];

/* 0x800FEC90 */
void UpdateMandaRuinsUnit(Unit *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsRibbonVariants, variant)(self);
}

extern UnitFunc g_rippleWeaponEffectVariants[];

/* 0x800F84B0 */
void UpdateRippleWeaponEffect(Unit *self)
{
    ENTITY_HANDLER(self, g_rippleWeaponEffectVariants, variant)(self);
}

extern SmallEntityFunc g_kimotomaESpawnerVariants[];

/* 0x800F8690 */
void KimotomaE_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_kimotomaESpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsASpawnerVariants[];

/* 0x800F6B48 */
void SaulKadaRuinsA_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsASpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsBSpawnerVariants[];

/* 0x800F9F08 */
void SaulKadaRuinsB_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsBSpawnerVariants, variant)(self);
}

extern ActorFunc g_birdbotDemoStates[];

/* 0x800AFCB8 */
void UpdateBirdbot_Demo(Actor *self)
{
    g_birdbotDemoStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsBGroupTriggerStates[];

/* 0x800F9CE0 */
void UpdateSaulKadaRuinsBGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsBGroupTriggerStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsEGroupTriggerStates[];

/* 0x800F757C */
void UpdateSaulKadaRuinsEGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsEGroupTriggerStates[self->state](self);
}

extern UnitFunc g_elysiumLightEffectVariants[];

/* 0x800F35B0 */
void UpdateElysiumLightEffect(Unit *self)
{
    ENTITY_HANDLER(self, g_elysiumLightEffectVariants, variant)(self);
}

extern SmallEntityFunc g_kimotomaCSpawnerVariants[];

/* 0x800F0F34 */
void KimotomaC_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_kimotomaCSpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_motherZoneCFadeTriggerStates[];

/* 0x800EF304 */
void UpdateMotherZoneCFadeTrigger(SmallEntity *self)
{
    g_motherZoneCFadeTriggerStates[self->state](self);
}

extern SmallEntityFunc g_motherZoneCSpawnerVariants[];

/* 0x800EF374 */
void MotherZoneC_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_motherZoneCSpawnerVariants, variant)(self);
}

extern EventSceneStepFunc g_eventScene14Steps[];

/* 0x800ED088 */
void RunEventScene14(EventScene *scene)
{
    g_eventScene14Steps[scene->step](scene);
}
