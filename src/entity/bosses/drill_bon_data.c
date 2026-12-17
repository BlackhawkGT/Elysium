#include "boss_functions.h"
#include "entity_helpers.h"
#include "state_tables.h"
#include "drill_bon_calls.h"
#include "drill_bon.h"
#include "scalar_types.h"

void DrillBon_RunThrownPhase(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_Init(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_RunStep(Actor *self);
void DrillBon_Init(Actor *self);
void DrillBon_RunStep(Actor *self);
void DrillBon_SetAirborne(Actor *self);
void DrillBon_RoamUntilAlerted(Actor *self);
void DrillBon_Die(Actor *self);
void Giwan_Turn(Actor *self);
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
ActorFunc g_drillBonVariant1States[] = {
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_drill_bon_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_drillBonSaulKadaRuinsBVariant1States, sizeof(g_drillBonSaulKadaRuinsBVariant1States)},
    {"DAT/ST27T.BIN", (void *)&g_drillBonSaulKadaRuinsBVariant2States, sizeof(g_drillBonSaulKadaRuinsBVariant2States)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonBuriedCollisionShape, sizeof(g_drillBonBuriedCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonRoamArea, sizeof(g_drillBonRoamArea)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonStates, sizeof(g_drillBonStates)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonSteps, sizeof(g_drillBonSteps)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonThrownPhases, sizeof(g_drillBonThrownPhases)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonVariant1States, sizeof(g_drillBonVariant1States)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonVariant2States, sizeof(g_drillBonVariant2States)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonVariant3CollisionShape, sizeof(g_drillBonVariant3CollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonVariant3EffectParts, sizeof(g_drillBonVariant3EffectParts)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonVariant3EffectPartsPadding, sizeof(g_drillBonVariant3EffectPartsPadding)},
    {0},
};
