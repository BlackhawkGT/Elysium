#include "poh_states.h"
#include "game_functions.h"
#include "state_tables.h"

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
void Poh_Variant1_SinkIntoGround(Actor *self);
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
