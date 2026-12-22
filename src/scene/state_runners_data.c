#include "common_entity_dispatchers.h"
#include "drill_bon_bomb_tether.h"
#include "entity_helpers.h"
#include "entity_pool_updates.h"
#include "event_scene_8.h"
#include "flares_and_glows.h"
#include "flutter_scene_effect_functions.h"
#include "fog_fader.h"
#include "galgalfummi_arena_controller.h"
#include "game_functions.h"
#include "nino_ruins_b_ambush.h"
#include "nino_ruins_bubbles.h"
#include "nino_ruins_currents.h"
#include "rising_sprite_stream.h"
#include "saul_kada_group_triggers.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "scene_resource_allocators.h"
#include "screen_wave_steps.h"
#include "sera_black_hole_steps.h"
#include "shoebafun_sparkle.h"
#include "short_entity_states.h"
#include "state_tables.h"
#include "units.h"

void StartDoorScene2(EventScene *scene);
void RunEventSceneTimeline(EventScene *scene);
void FinishDoorScene2(EventScene *scene);

/* 0x800EFC3C in DAT/ST1AT.BIN (US 0x800EFF48) */
EventSceneStepFunc g_doorScene2Steps[3] = {
    StartDoorScene2,
    RunEventSceneTimeline,
    FinishDoorScene2,
};

void GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow(Unit *state);
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash(Unit *state);
void GemeinschaftGlydeCarGlow_CalincaTundraB_InitSteadyGlow(Unit *unit);
void GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow(Unit *self);
void DespawnSmallEntity(SmallEntity *self);
void SeraBlackHole_Init(Unit *self);
void BolaShotSpinTrail_Init(SmallEntity *self);
void BolaShotSpinTrail_DrawAndFade(SmallEntity *self);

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

/* 0x801014BC in DAT/ST5CT.BIN */
UnitFunc g_seraBlackHoleStates[] = {
    SeraBlackHole_Init,
    SeraBlackHole_RunStep,
    DespawnUnit,
};

/* 0x80108354 in DAT/ST12T.BIN and DAT/ST13T.BIN */
SmallEntityFunc g_bolaShotSpinTrailStates[] = {
    BolaShotSpinTrail_Init,
    BolaShotSpinTrail_DrawAndFade,
};

void BalKaccheAreaTrigger_Init(SmallEntity *self);
void BalKaccheAreaTrigger_WatchCellArea(SmallEntity *self);

/* 0x8010736C in DAT/ST28T.BIN and DAT/ST55T.BIN */
SmallEntityFunc g_stageSmallEntityStates[] = {
    BalKaccheAreaTrigger_Init,
    BalKaccheAreaTrigger_WatchCellArea,
    DespawnSmallEntity,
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

void StartAtRandomPosition(Unit *self);
void UpdateTravelingPulseGlow(Unit *self);
void StartSparkingGlow(Unit *self);
void StartAnimatedQuadAtFrame4(Unit *self);

/* 0x800F48D8 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectLensFlareStates[] = {
    StartLensFlare,
    UpdateLensFlare,
    DespawnUnit,
};

/* 0x800F48E4 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectTravelingPulseGlowStates[] = {
    StartAtRandomPosition,
    UpdateTravelingPulseGlow,
    DespawnUnit,
};

/* 0x800F48FC in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectSparkingGlowStates[] = {
    StartSparkingGlow,
    UpdateSparkingGlow,
    DespawnUnit,
};

/* 0x800F4908 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectSpinningStarFlashStates[] = {
    StartWithRandomDrift,
    UpdateSpinningStarFlash,
    DespawnUnit,
};

/* 0x800F4920 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectAnimatedQuadStates[] = {
    StartAnimatedQuadAtFrame4,
    DrawAnimatedQuadFrame,
    DespawnUnit,
};

void FlutterSceneEffects_FlickerOrangeTint(Unit *self);
void FlutterSceneEffects_StartRisingSprite(Unit *self);
void FlutterSceneEffects_StartArcAndSpawn(Unit *self);
void ArcAndSpawnUnitOnImpact(Unit *self);
void FlutterSceneEffects_StartWhiteFlash(Unit *self);
void FlutterSceneEffects_StartArcUntilCollision(Unit *self);
void ArcUntilMapCollision(Unit *self);
void LeaveFlutterSceneEffectsTrailEveryOtherFrame(Unit *self);

/* 0x800F031C */
UnitFunc g_flutterSceneEffectOrangeTintStates[] = {
    FlutterSceneEffects_StartOrangeTint,
    FlutterSceneEffects_FlickerOrangeTint,
    DespawnUnit,
};

/* 0x800F0328 */
UnitFunc g_flutterSceneEffectRisingSpriteStates[] = {
    FlutterSceneEffects_StartRisingSprite,
    FlutterSceneEffects_RiseAndAnimate,
    DespawnUnit,
};

/* 0x800F0334 */
UnitFunc g_flutterSceneEffectArcAndSpawnStates[] = {
    FlutterSceneEffects_StartArcAndSpawn,
    ArcAndSpawnUnitOnImpact,
    DespawnUnit,
};

/* 0x800F0340 */
UnitFunc g_flutterSceneEffectWhiteFlashStates[] = {
    FlutterSceneEffects_StartWhiteFlash,
    FlutterSceneEffects_FadeWhiteFlash,
    DespawnUnit,
};

/* 0x800F034C */
UnitFunc g_flutterSceneEffectArcUntilCollisionStates[] = {
    FlutterSceneEffects_StartArcUntilCollision,
    ArcUntilMapCollision,
    DespawnUnit,
};

/* 0x800F0364 */
UnitFunc g_flutterSceneEffectTrailStates[] = {
    FlutterSceneEffects_StartTrail,
    LeaveFlutterSceneEffectsTrailEveryOtherFrame,
    DespawnUnit,
};

void FadeInFogColor(Unit *self, FogFaderWork *data);

/* 0x800FB720 */
void (*g_fogFaderStates[])(Unit *self, FogFaderWork *data) = {
    InitFogFader,
    FadeInFogColor,
    FadeOutFogColor,
};

void StartDoorScene1(EventScene *scene);
void FinishDoorScene1(EventScene *scene);
void BeginAreaTransitionScene(EventScene *scene);
void FinishDoorScene6(EventScene *scene);

/* 0x800F4B58 in DAT/ST08T.BIN */
EventSceneStepFunc g_doorScene1Steps[] = {
    StartDoorScene1,
    RunEventSceneTimeline,
    FinishDoorScene1,
};

/* 0x800FFE80 in DAT/ST1902T.BIN */
EventSceneStepFunc g_eventScene8Steps[] = {
    StartEventScene8,
    AdvanceEventScene8,
    FinishEventAfterAreaChange,
};

/* 0x801013EC in DAT/ST0FT.BIN */
EventSceneStepFunc g_doorScene6Steps[] = {
    BeginAreaTransitionScene,
    RunEventSceneTimeline,
    FinishDoorScene6,
};
