#include "callback_adapters.h"
#include "collision_shape.h"
#include "effect_functions.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_ids.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "stage_prop_functions.h"
#include "stage_prop_state_dispatch.h"
#include "state_tables.h"

void DefensePlatformAProps_RunVariant(Model *self);
void RuminoaShopProps_Init(Model *self);
void RuminoaShopProps_RunVariant(Model *self);
void NinoHangarProps_RunVariant(Model *self);

/* 0x800EE2CC in DAT/ST1AT.BIN */
ModelFunc g_ruminoaShopPropsStates[3] = {
    RuminoaShopProps_Init,
    RuminoaShopProps_RunVariant,
    DoNothing,
};

void StageProps_Init(Model *self);
void PokteMayorsHomeProps_DoNothing(Model *self);
void StageProps_DoNothing(Model *self);
void StageProps_DoNothing2(Model *self);
void IcefieldProps_InitSpinAndBob(Model *self);
void IcefieldProps_SpinAndBob(Model *self);
void IcefieldProps_InitExaminable(Model *self);
void DefensePlatformAProps_Init(Model *self);
void DefensePlatformBProps_LiftWaitAtTop(Model *self);
void DefensePlatformBProps_LiftLower(Model *self);
void DefensePlatformBProps_LiftRaiseWhenCalled(Model *self);

/* 0x800EB0BC in DAT/ST32T.BIN */
ModelFunc g_pokteMayorsHomePropsStates[] = {
    StageProps_Init,
    PokteMayorsHomeProps_DoNothing,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x800FCE40 in DAT/ST1D01T.BIN */
ModelFunc g_icefieldPropsSpinAndBobSteps[] = {
    IcefieldProps_InitSpinAndBob,
    IcefieldProps_SpinAndBob,
    RemoveModelState,
};

/* 0x800FCE4C in DAT/ST1D01T.BIN */
ModelFunc g_icefieldPropsExaminableSteps[] = {
    IcefieldProps_InitExaminable,
    IcefieldProps_SetFlagWhenExamined,
    RemoveModelState,
};

/* 0x80104F4C in DAT/ST15T.BIN */
ModelFunc g_defensePlatformAPropsStates[] = {
    DefensePlatformAProps_Init,
    DefensePlatformAProps_RunVariant,
};

/* 0x80105B00 in DAT/ST16T.BIN */
ModelFunc g_defensePlatformBPropsLiftSteps[] = {
    DefensePlatformBProps_LiftWaitAtTop,
    DefensePlatformBProps_LiftLower,
    DefensePlatformBProps_LiftRaiseWhenCalled,
};

void Stage00Props_SpinKind4(Model *self);
void YosyonkeBProps_SlideUntilCueTime(Model *self);
void KitoVillageProps_RunVariant(Model *self);
void YosyonkeLandingPadProps_Init(Model *self);
void YosyonkeLandingPadProps_Examine(Model *self);
void UpdateOpeningPart2Props_Stand(Model *self);
void UpdateOpeningPart2Props_Spin(Model *self);
void UpdateOpeningPart2Props_MoveOnCue6(Model *self);
void UpdateOpeningPart2Props_MoveAndTurnOnCue6(Model *self);
void DefensePlatformBProps_TurnToHeading0AtCue(Model *self);
void DefensePlatformBProps_TurnToHeading180AtCue(Model *self);
void DefensePlatformBProps_RunBattleLift(Model *self);
void DefensePlatformBProps_BattleLiftRaiseWhenFlagSet(Model *self);
void DefensePlatformBProps_BattleLiftLower(Model *self);

/* 0x800EF748 in DAT/ST00T.BIN */
ModelFunc g_stage00PropsStates[] = {
    Stage00Props_Init,
    Stage00Props_SpinKind4,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x800EFDC0 in DAT/ST0AT.BIN */
ModelFunc g_yosyonkeBPropsStates[] = {
    InitModelVariantOrRemove,
    YosyonkeBProps_SlideUntilCueTime,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x800F2488 in DAT/ST20T.BIN */
ModelFunc g_kitoVillagePropsStates[] = {
    StageProps_Init,
    KitoVillageProps_RunVariant,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x800F4A10 in DAT/ST08T.BIN */
ModelFunc g_yosyonkeLandingPadPropsStates[] = {
    YosyonkeLandingPadProps_Init,
    YosyonkeLandingPadProps_Examine,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x800F5F3C in DAT/ST03T.BIN */
ModelFunc g_openingPart2PropsVariants[] = {
    UpdateOpeningPart2Props_Stand,
    UpdateOpeningPart2Props_Spin,
    UpdateOpeningPart2Props_MoveOnCue6,
    UpdateOpeningPart2Props_MoveAndTurnOnCue6,
};

/* 0x800FE860 in DAT/ST3BT.BIN */
ModelFunc g_kimotomaEPropsVariants[] = {
    KimotomaEProps_TakeDamageIfBreakable,
};

/* 0x801012FC in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFPropsVariants[] = {
    StageProps_DoNothing,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x80104F54 in DAT/ST15T.BIN */
Handler g_defensePlatformAPropsVariants[] = {
    DoNothing,
};

/* 0x80105AF0 in DAT/ST16T.BIN */
ModelFunc g_defensePlatformBPropsVariants[] = {
    DefensePlatformBProps_TurnToHeading0AtCue,
    DefensePlatformBProps_TurnToHeading180AtCue,
    DefensePlatformBProps_RunLift,
    DefensePlatformBProps_RunBattleLift,
};

/* 0x80105B0C in DAT/ST16T.BIN */
ModelFunc g_defensePlatformBPropsBattleLiftSteps[] = {
    DefensePlatformBProps_BattleLiftRaiseWhenFlagSet,
    DefensePlatformBProps_BattleLiftWaitAtTop,
    DefensePlatformBProps_BattleLiftLower,
};

/* 0x800FCE58 in DAT/ST1D01T.BIN */
ModelFunc *g_icefieldPropsVariants[2] = {
    g_icefieldPropsSpinAndBobSteps,
    g_icefieldPropsExaminableSteps,
};

void StageProps_DoNothing3(Model *self);
void NinoRuinsPressurePlate_Init(Model *self);
void NinoRuinsPressurePlate_RunVariant(Model *self);
void NinoRuinsWeightSwitch_SinkWhenRidden(Model *self);
void NinoHangarProps_Init(Model *self);

/* 0x800F2024 in DAT/ST04T.BIN */
ModelFunc g_flutterBridgePropsStates[] = {
    InitModelVariantOrRemove,
    StageProps_DoNothing,
    StageProps_DoNothing2,
    StageProps_DoNothing3,
};

/* 0x800FB764 in DAT/ST36T.BIN */
ModelFunc g_ninoRuinsPressurePlateStates[] = {
    NinoRuinsPressurePlate_Init,
    NinoRuinsPressurePlate_RunVariant,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x800FC5AC in DAT/ST37T.BIN */
ModelFunc g_ninoRuinsWeightSwitchStates[] = {
    NinoRuinsPressurePlate_Init,
    NinoRuinsWeightSwitch_SinkWhenRidden,
    StageProps_DoNothing,
    StageProps_DoNothing2,
};

/* 0x80107764 in DAT/ST1802T.BIN */
ModelFunc g_ninoHangarPropsStates[] = {
    NinoHangarProps_Init,
    NinoHangarProps_RunVariant,
};

void DefensePlatformBProps_Init(Model *self);
void DefensePlatformBProps_RunVariant(Model *self);

/* 0x80105AE4 */
ModelFunc g_defensePlatformBPropsStates[] = {
    DefensePlatformBProps_Init,
    DefensePlatformBProps_RunVariant,
};

void NinoHangarProps_CollideAndDrawShadow(Model *self);

/* 0x8010777C in DAT/ST1802T.BIN */
ModelFunc g_ninoHangarPropsVariants[] = {
    NinoHangarProps_CollideAndDrawShadow,
    NinoHangarProps_CollideAndDrawShadow,
    DoNothing,
    DoNothing,
};

void KimotomaFProps_Init(Model *self);
void KimotomaFProps_RunVariant(Model *self);

/* 0x801012F0 in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFPropsStates[2] = {
    KimotomaFProps_Init,
    KimotomaFProps_RunVariant,
};

/* JP 0x801012F8; US 0x80101878 in DAT/ST3C01T.BIN */
uint8_t g_kimotomaFPropsUnusedModels[4] = {
    0,
    1,
    2,
    3,
};

void YosyonkeCityProps_Init(Model *self);
void YosyonkeCityProps_RunVariant(Model *self);

/* 0x800F2C34 */
ModelFunc g_yosyonkeCityPropsStates[] = {
    YosyonkeCityProps_Init,
    YosyonkeCityProps_RunVariant,
    RemoveModelState,
};

void FlutterLivingAreaProps_Init(Model *self);
void DoNothingForModel(Model *self);
void DoNothingForModel2(Model *self);
void DoNothingForModel3(Model *self);

/* 0x800E9084 */
ModelFunc g_flutterLivingAreaPropsStates[] = {
    FlutterLivingAreaProps_Init,
    DoNothingForModel,
    DoNothingForModel2,
    DoNothingForModel3,
};

void FlutterBedroomProps_Init(Model *self);
void FlutterBedroomProps_RunVariant(Model *self);

/* 0x800EB760 */
ModelFunc g_flutterBedroomPropsStates[4] = {
    FlutterBedroomProps_Init,
    FlutterBedroomProps_RunVariant,
    DoNothingForModel,
    DoNothingForModel2,
};

/* 0x800EB73C */
CollisionCylinder g_flutterBedroomKind0CollisionShapes = { 0, 0, 0, 8, -72, 8 };

/* 0x800EB748 */
CollisionCylinder g_flutterBedroomKind1CollisionShapes = { 0, 0, 0, 8, -8, 8 };

/* 0x800EB754 */
CollisionCylinder g_flutterBedroomKind2CollisionShapes = { 0, 0, -40, 88, -48, 0 };

/* 0x800EB770 */
uint8_t g_flutterBedroomPropMessages[8] = {
    MESSAGE_FLUTTER_B_ROLLS_DOLL, MESSAGE_FLUTTER_B_PRESENT_IN_USE, 0, MESSAGE_FLUTTER_B_PLANT, 0, 0, 0,
    MESSAGE_FLUTTER_B_JAR,
};

/* 0x800F2C04 */
CollisionShape g_yosyonkeCityLiftablePropCollisionShape = { -24, 24, -24, 24, -24, 24 };

/* 0x800F2C10 */
CollisionCylinder g_yosyonkeCityLiftablePropExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, -16 },
};

/* 0x800F2C1C */
CollisionShape g_yosyonkeCityExaminablePropCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x800F2C28 */
CollisionCylinder g_yosyonkeCityExaminablePropExtraCollisionShapes[1] = {
    { 0, 0, 0, 16, -64, 64 },
};

/* 0x800F49F8 */
CollisionShape g_yosyonkeLandingPadCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x800F4A04 */
CollisionCylinder g_yosyonkeLandingPadExtraCollisionShapes[1] = {
    { 0, 0, 0, 16, -64, 64 },
};

/* 0x800FCE60 */
CollisionCylinder g_examinablePropCollisionShapes = { 0, 0, 0, 40, -256, 256 };

/* 0x800FE84C */
CollisionShape g_kimotomaEPropsCollisionShape = { -32, 32, -64, 0, -32, 32 };

/* 0x801012CC */
CollisionShape g_kimotomaFPropsCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x801012D8 */
int16_t g_unusedKimotomaFPropsData[12] = {
    0, 0, -88, 88, -48, 0, 0, 0, 0, 64, -160, 64,
};

/* 0x80104F40 */
CollisionShape g_defensePlatformAPropsCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x80105AAC */
CollisionShape g_defensePlatformBPropsCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x80105AB8 */
CollisionCylinder g_defensePlatformBPropsExtraCollisionShapes[1] = {
    { 0, 0, -88, 88, -48, 0 },
};

/* 0x80107758 */
CollisionShape g_ninoHangarPropsCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x8010776C */
uint8_t g_ninoHangarPropsModels[16] = {
    0, 2, 4, 5, 0, 0, 0, 0, 1, 3, 2, 2, 0, 0, 0, 0,
};

/* 0x800F5F4C in DAT/ST03T.BIN */
CollisionShape g_openingPart2PropsCollisionShape = { -128, 128, -128, 128, -128, 128 };

void KimotomaEProps_Init(Model *self);
void KimotomaEProps_RunVariant(Model *self);

/* 0x800FE858 */
ModelFunc g_kimotomaEPropsStates[] = {
    KimotomaEProps_Init,
    KimotomaEProps_RunVariant,
};
