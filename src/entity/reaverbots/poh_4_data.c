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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_poh_4_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_pohLargeFormSteps, sizeof(g_pohLargeFormSteps)},
    {"DAT/ST10T.BIN", (void *)&g_pohLargeFormSteps, sizeof(g_pohLargeFormSteps)},
    {"DAT/ST1101T.BIN", (void *)&g_pohLargeFormSteps, sizeof(g_pohLargeFormSteps)},
    {"DAT/ST11T.BIN", (void *)&g_pohLargeFormSteps, sizeof(g_pohLargeFormSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_pohLargeFormSteps, sizeof(g_pohLargeFormSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_pohLargeFormSteps, sizeof(g_pohLargeFormSteps)},
    {"DAT/ST26T.BIN", (void *)&g_pohVariant1LargeFormSteps, sizeof(g_pohVariant1LargeFormSteps)},
    {"DAT/ST26T.BIN", (void *)&g_pohVariant1MoveVariants, sizeof(g_pohVariant1MoveVariants)},
    {0},
};
