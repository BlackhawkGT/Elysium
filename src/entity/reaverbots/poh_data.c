#include "entity_helpers.h"
#include "game_functions.h"
#include "poh_states.h"
#include "scalar_types.h"
#include "state_tables.h"

void Poh_Init(Actor *self);
void Poh_RunSmallFormStep(Actor *self);
void Poh_SwitchToLargeModel(Actor *self);
void Poh_RunLargeFormStep(Actor *self);
void RemoveActorState(Actor *self);
void Poh_RiseFromGround(Actor *self);
void Poh_WanderInZigzag(Actor *self);
void Poh_WaitWhilePlayerClose(Actor *self);
void Poh_FallWhileSmall(Actor *self);
void Poh_StartGrowing(Actor *self);
void Poh_SinkIntoGround(Actor *self);
void Poh_FadeOut(Actor *self);
void Poh_WaitUnderground(Actor *self);

/* 0x800F2DF0 in DAT/ST11T.BIN */
ActorFunc g_pohStates[5] = {
    Poh_Init, Poh_RunSmallFormStep, Poh_SwitchToLargeModel, Poh_RunLargeFormStep, RemoveActorState,
};

/* 0x800F2E04 in DAT/ST11T.BIN */
ActorFunc g_pohSmallFormSteps[8] = {
    Poh_RiseFromGround, Poh_WanderInZigzag, Poh_WaitWhilePlayerClose, Poh_FallWhileSmall, Poh_StartGrowing,
    Poh_SinkIntoGround, Poh_FadeOut,        Poh_WaitUnderground,
};

void Poh_InitVariant2(Actor *self);
void Poh_Variant1_RunSmallFormStep(Actor *self);
void Poh_SwitchToVariant3(Actor *self);
void Poh_Variant1_RunLargeFormStep(Actor *self);
void Poh_Variant1_RiseFromGround(Actor *self);
void Poh_Variant1_MoveByVariant(Actor *self);
void Poh_Variant1_WaitWhilePlayerClose(Actor *self);
void Poh_Variant1_FallWhileSmall(Actor *self);
void Poh_Variant1_SinkIntoGround(Actor *self);
void Poh_PlayMotion1ThenFinish(Actor *self);

/* 0x800FB194 in DAT/ST26T.BIN */
ActorFunc g_pohVariant1States[] = {
    Poh_InitVariant2, Poh_Variant1_RunSmallFormStep, Poh_SwitchToVariant3, Poh_Variant1_RunLargeFormStep,
    RemoveActorState,
};

/* 0x800FB1A8 in DAT/ST26T.BIN */
ActorFunc g_pohVariant1SmallFormSteps[] = {
    Poh_Variant1_RiseFromGround, Poh_Variant1_MoveByVariant, Poh_Variant1_WaitWhilePlayerClose,
    Poh_Variant1_FallWhileSmall, Poh_StartGrowing,           Poh_Variant1_SinkIntoGround,
    Poh_PlayMotion1ThenFinish,
};

/* 0x800F9F24 in DAT/ST1001T.BIN */
CollisionShape g_pohCollisionShape = {
    -96, 96, -288, 0, -96, 96,
};

void Poh_GrowToFullSize(Actor *self);
void Poh_ChasePlayer(Actor *self);
void Poh_BumpBack(Actor *self);
void Poh_FallWhileLarge(Actor *self);
void Poh_Stagger(Actor *self);
void Poh_Explode(Actor *self);
void Poh_SinkIntoGroundWhileLarge(Actor *self);
void Poh_WalkOnAfterBump(Actor *self);

/* 0x800F2E24 in DAT/ST11T.BIN */
ActorFunc g_pohLargeFormSteps[8] = {
    Poh_GrowToFullSize,           Poh_ChasePlayer,     Poh_BumpBack, Poh_FallWhileLarge, Poh_Stagger, Poh_Explode,
    Poh_SinkIntoGroundWhileLarge, Poh_WalkOnAfterBump,
};

void Poh_Variant1_ChasePlayer(Actor *self);
void Poh_Variant1_BumpBack(Actor *self);
void Poh_Variant1_FallWhileLarge(Actor *self);
void Poh_Variant1_Stagger(Actor *self);
void Poh_Variant1_Explode(Actor *self);
void Poh_Variant1_WalkOnAfterBump(Actor *self);
void Poh_RunMoveSequence(Actor *self);
void Poh_Variant1_HoldPose(Actor *self);

/* 0x800FB1C4 in DAT/ST26T.BIN */
ActorFunc g_pohVariant1LargeFormSteps[] = {
    Poh_GrowToFullSize,   Poh_Variant1_ChasePlayer, Poh_Variant1_BumpBack,       Poh_Variant1_FallWhileLarge,
    Poh_Variant1_Stagger, Poh_Variant1_Explode,     Poh_Variant1_SinkIntoGround, Poh_Variant1_WalkOnAfterBump,
};

/* 0x800FB1E4 in DAT/ST26T.BIN */
ActorFunc g_pohVariant1MoveVariants[] = {
    Poh_RunMoveSequence,
    Poh_Variant1_HoldPose,
    DoNothing,
};
