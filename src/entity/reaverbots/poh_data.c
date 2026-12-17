#include "poh_states.h"
#include "entity_helpers.h"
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_poh_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_pohSmallFormSteps, sizeof(g_pohSmallFormSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_pohStates, sizeof(g_pohStates)},
    {"DAT/ST10T.BIN", (void *)&g_pohSmallFormSteps, sizeof(g_pohSmallFormSteps)},
    {"DAT/ST10T.BIN", (void *)&g_pohStates, sizeof(g_pohStates)},
    {"DAT/ST1101T.BIN", (void *)&g_pohSmallFormSteps, sizeof(g_pohSmallFormSteps)},
    {"DAT/ST1101T.BIN", (void *)&g_pohStates, sizeof(g_pohStates)},
    {"DAT/ST11T.BIN", (void *)&g_pohSmallFormSteps, sizeof(g_pohSmallFormSteps)},
    {"DAT/ST11T.BIN", (void *)&g_pohStates, sizeof(g_pohStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_pohSmallFormSteps, sizeof(g_pohSmallFormSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_pohStates, sizeof(g_pohStates)},
    {"DAT/ST1DT.BIN", (void *)&g_pohSmallFormSteps, sizeof(g_pohSmallFormSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_pohStates, sizeof(g_pohStates)},
    {"DAT/ST26T.BIN", (void *)&g_pohVariant1SmallFormSteps, sizeof(g_pohVariant1SmallFormSteps)},
    {"DAT/ST26T.BIN", (void *)&g_pohVariant1States, sizeof(g_pohVariant1States)},
    {0},
};
