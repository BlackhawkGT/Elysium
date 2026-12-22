#include "boss_functions.h"
#include "collision_shape.h"
#include "drill_bon.h"
#include "drill_bon_calls.h"
#include "entity_helpers.h"
#include "scalar_types.h"
#include "state_tables.h"

void DrillBon_RunThrownPhase(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_Init(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_RunStep(Actor *self);
void DrillBon_Init(Actor *self);
void DrillBon_RunStep(Actor *self);
void DrillBon_SetAirborne(Actor *self);
void DrillBon_RoamUntilAlerted(Actor *self);
void DrillBon_Die(Actor *self);
void DrillBon_RecoverFromFall(Actor *self);
void DrillBon_ChargeWithDrill(Actor *self);
void DrillBon_LaunchArmAboveHalfLife(Actor *self);
void DrillBon_LobProjectiles(Actor *self);
void DrillBon_LaunchArm(Actor *self);

/* 0x801008DC */
ActorFunc g_drillBonSaulKadaRuinsBVariant1States[] = {
    DrillBon_SaulKadaRuinsB_Variant1_Init,
    DrillBon_SaulKadaRuinsB_Variant1_RunStep,
    RemoveActorState,
};

/* 0x80106B30 */
ActorFunc g_drillBonStates[] = {
    DrillBon_Init,
    DrillBon_RunStep,
    RemoveActorState,
};

/* 0x80106B3C */
ActorFunc g_drillBonSteps[] = {
    DrillBon_SetAirborne,
    DrillBon_RoamUntilAlerted,
    DrillBon_Die,
    DrillBon_RunThrownPhase,
    DrillBon_RecoverFromFall,
    DrillBon_ChargeWithDrill,
    DrillBon_LaunchArmAboveHalfLife,
    DrillBon_LobProjectiles,
    DrillBon_LaunchArm,
};

void DrillBon_CarryUntilThrown(Actor *self);
void DrillBon_BounceAndLand(Actor *self);
void DrillBon_Variant1_Init(Actor *self);
void DrillBon_Variant1_HoldItem(Actor *self);
void DrillBon_RemoveActorState();

/* 0x80106B74 */
ActorFunc g_drillBonThrownPhases[] = {
    DrillBon_CarryUntilThrown,
    DrillBon_FallAfterThrow,
    DrillBon_BounceAndLand,
};

/* 0x80106BA8 */
Handler g_drillBonVariant1States[] = {
    DrillBon_Variant1_Init,
    DrillBon_Variant1_HoldItem,
    DrillBon_RemoveActorState,
};

void DrillBon_Variant2_RemoveActor(struct Actor *self);
void DrillBon_SaulKadaRuinsB_Variant2_Init(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant2_RunVariant(Actor *self, EventScene *scene);
void DrillBon_Variant2_Init(Actor *self);
void DrillBon_Variant2_RunVariant(Actor *self, EventScene *scene);

/* 0x80100900 */
Handler g_drillBonSaulKadaRuinsBVariant2States[] = {
    DrillBon_SaulKadaRuinsB_Variant2_Init,
    DrillBon_SaulKadaRuinsB_Variant2_RunVariant,
    DrillBon_RemoveActorState,
};

/* 0x80106BB4 */
Handler g_drillBonVariant2States[] = {
    DrillBon_Variant2_Init,
    DrillBon_Variant2_RunVariant,
    DrillBon_Variant2_RemoveActor,
};

/* 0x80106B0C */
CollisionShape g_drillBonBuriedCollisionShape = { -100, 100, -320, 0, -100, 100 };

/* 0x80106B94 */
DrillBonRoamArea g_drillBonRoamArea = { { -2, -16, 8, 15 }, { { 1024, -64, -1024, 0 }, { 1024, -576, -4096, 0 } } };

/* 0x80106BCC */
CollisionShape g_drillBonVariant3CollisionShape = { -160, 160, -320, 0, -160, 160 };

/* 0x80106BE4 */
uint8_t g_drillBonVariant3EffectParts[3] = { 3, 4, 7 };

/* 0x80106BE7 - unused bytes */
uint8_t g_drillBonVariant3EffectPartsPadding = 0;

/* 0x80106B00 */
CollisionShape g_drillBonCollisionShape = { -100, 100, -320, 140, -100, 100 };

/* 0x80106B18 */
CollisionCylinder g_drillBonExtraCollisionShapes[2] = {
    { 0, 0, 0, 240, -240, 240 },
    { 0, 0, 192, 240, -240, 240 },
};

void DrillBon_SaulKadaRuinsB_Variant1_WaitUntilHelpingTron(Actor *self);
void DrillBon_FlyAtTarget(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_FlinchAndRecoverHeight(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_CarryAndThrowTarget(Actor *self);

/* 0x801008E8 */
ActorFunc g_drillBonSaulKadaRuinsBVariant1Steps[] = {
    DrillBon_SaulKadaRuinsB_Variant1_WaitUntilHelpingTron,
    DrillBon_FlyAtTarget,
    DrillBon_SaulKadaRuinsB_Variant1_FlinchAndRecoverHeight,
    DrillBon_SaulKadaRuinsB_Variant1_CarryAndThrowTarget,
};

/* 0x801008F8 */
int16_t g_unusedDrillBonHalfwords[4] = {
    -1024,
    -256,
    -1536,
    0,
};

void DrillBon_Variant2_DriveAndDescend(Actor *self, EventScene *scene);
void DrillBon_Variant2_DriveAndTurn(Actor *self, struct EventScene *context);
void DrillBon_Variant2_SpinAndDriveOff(Actor *self, EventScene *scene);

/* 0x80106BC0 */
ActorSceneFunc g_drillBonVariant2SceneMoves[] = {
    DrillBon_Variant2_DriveAndDescend,
    DrillBon_Variant2_DriveAndTurn,
    DrillBon_Variant2_SpinAndDriveOff,
};
