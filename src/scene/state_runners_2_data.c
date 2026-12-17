#include "drill_bon_bomb_tether.h"
#include "entity_helpers.h"
#include "entity_pool_updates.h"
#include "flares_and_glows.h"
#include "game_functions.h"
#include "state_tables.h"
#include "flutter_scene_effect_functions.h"
#include "common_entity_dispatchers.h"
#include "fog_fader.h"
#include "rising_sprite_stream.h"
#include "shoebafun_sparkle.h"
#include "short_entity_states.h"
#include "screen_wave_steps.h"
#include "units.h"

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

void ScreenWave_Init(Unit *self, ScreenWaveData *data);
void SeraTeleportFlash_MotherZoneD_Init(Unit *self, CounterUnitData *data);
void SeraTeleportFlash_MotherZoneD_DrawUntilDone(Unit *self, CounterUnitData *data);
void SeraChargeSparkle_MotherZoneD_Init(Unit *self, CounterUnitData *data);
void SeraChargeSparkle_MotherZoneD_RiseAndGlow(Unit *self, CounterUnitData *data);
void FadeInFogColor(Unit *self, FogFaderWork *data);
void RisingSpriteStream_Init(Unit *self, StreamUnitData *data);
void StarburstFlash_NinoRoof_Init(Unit *self, uint8_t *data);
void StarburstFlash_NinoRoof_DrawUntilExpired(Unit *self, uint8_t *rays);

/* 0x800EF994 in DAT/ST00T.BIN */
Handler g_screenWaveStates[] = {
    ScreenWave_Init,
    ScreenWave_Run,
    DespawnUnit,
};

/* 0x800FB58C in DAT/ST26T.BIN */
CounterUnitFunc g_shoebafunSparkleStates[] = {
    ShoebafunSparkle_Init,
    ShoebafunSparkle_Rise,
};

/* 0x800FB67C */
CounterUnitFunc g_seraTeleportFlashMotherZoneDStates[] = {
    SeraTeleportFlash_MotherZoneD_Init,
    SeraTeleportFlash_MotherZoneD_DrawUntilDone,
};

/* 0x800FB684 */
CounterUnitFunc g_seraChargeSparkleMotherZoneDStates[] = {
    SeraChargeSparkle_MotherZoneD_Init,
    SeraChargeSparkle_MotherZoneD_RiseAndGlow,
};

/* 0x800FB720 */
void (*g_fogFaderStates[])(Unit *self, FogFaderWork *data) = {
    InitFogFader,
    FadeInFogColor,
    FadeOutFogColor,
};

/* 0x80101314 in DAT/ST0FT.BIN */
StreamUnitFunc g_risingSpriteStreamStates[] = {
    RisingSpriteStream_Init,
    RisingSpriteStream_Update,
    RemoveUnitAndLinkedModel,
};

/* 0x80107BBC in DAT/ST1802T.BIN */
void (*g_starburstFlashNinoRoofStates[])(Unit *self, uint8_t *data) = {
    StarburstFlash_NinoRoof_Init,
    StarburstFlash_NinoRoof_DrawUntilExpired,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_state_runners_2_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST0FT.BIN", (void *)&g_risingSpriteStreamStates, sizeof(g_risingSpriteStreamStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectAnimatedQuadStates, sizeof(g_cutsceneLightEffectAnimatedQuadStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectLensFlareStates, sizeof(g_cutsceneLightEffectLensFlareStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectSparkingGlowStates, sizeof(g_cutsceneLightEffectSparkingGlowStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectSpinningStarFlashStates, sizeof(g_cutsceneLightEffectSpinningStarFlashStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectTravelingPulseGlowStates, sizeof(g_cutsceneLightEffectTravelingPulseGlowStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterSceneEffectArcAndSpawnStates, sizeof(g_flutterSceneEffectArcAndSpawnStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterSceneEffectArcUntilCollisionStates, sizeof(g_flutterSceneEffectArcUntilCollisionStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterSceneEffectOrangeTintStates, sizeof(g_flutterSceneEffectOrangeTintStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterSceneEffectRisingSpriteStates, sizeof(g_flutterSceneEffectRisingSpriteStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterSceneEffectTrailStates, sizeof(g_flutterSceneEffectTrailStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterSceneEffectWhiteFlashStates, sizeof(g_flutterSceneEffectWhiteFlashStates)},
    {"DAT/ST26T.BIN", (void *)&g_shoebafunSparkleStates, sizeof(g_shoebafunSparkleStates)},
    {"DAT/ST27T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST27T.BIN", (void *)&g_shoebafunSparkleStates, sizeof(g_shoebafunSparkleStates)},
    {"DAT/ST28T.BIN", (void *)&g_risingSpriteStreamStates, sizeof(g_risingSpriteStreamStates)},
    {"DAT/ST28T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST2FT.BIN", (void *)&g_risingSpriteStreamStates, sizeof(g_risingSpriteStreamStates)},
    {"DAT/ST3302T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST33T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST34T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST34T.BIN", (void *)&g_shoebafunSparkleStates, sizeof(g_shoebafunSparkleStates)},
    {"DAT/ST36T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST37T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST38T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST40T.BIN", (void *)&g_shoebafunSparkleStates, sizeof(g_shoebafunSparkleStates)},
    {"DAT/ST41T.BIN", (void *)&g_shoebafunSparkleStates, sizeof(g_shoebafunSparkleStates)},
    {"DAT/ST42T.BIN", (void *)&g_shoebafunSparkleStates, sizeof(g_shoebafunSparkleStates)},
    {"DAT/ST48T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST4BT.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST4CT.BIN", (void *)&g_seraChargeSparkleMotherZoneDStates, sizeof(g_seraChargeSparkleMotherZoneDStates)},
    {"DAT/ST4CT.BIN", (void *)&g_seraTeleportFlashMotherZoneDStates, sizeof(g_seraTeleportFlashMotherZoneDStates)},
    {"DAT/ST52T.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectAnimatedQuadStates, sizeof(g_cutsceneLightEffectAnimatedQuadStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectLensFlareStates, sizeof(g_cutsceneLightEffectLensFlareStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectSparkingGlowStates, sizeof(g_cutsceneLightEffectSparkingGlowStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectSpinningStarFlashStates, sizeof(g_cutsceneLightEffectSpinningStarFlashStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectTravelingPulseGlowStates, sizeof(g_cutsceneLightEffectTravelingPulseGlowStates)},
    {"DAT/ST5BT.BIN", (void *)&g_screenWaveStates, sizeof(g_screenWaveStates)},
    {0},
};
