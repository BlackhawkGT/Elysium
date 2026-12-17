#include "frongel_manda_variant_steps.h"
#include "reaverbot_functions.h"
#include "state_tables.h"
#include "game_globals.h"

void Frongel_Variant1_Init(Actor *self);
void Frongel_Variant1_RunStep(Actor *self);
void Frongel_Variant1_RunCarriedStep(Actor *self);
void Frongel_Variant1_Die(Actor *self);
void Frongel_Variant1_ChooseStartStep(Actor *self);
void Frongel_Variant1_WaitForPlayer(Actor *self);
void Frongel_Variant1_HopAlongPath(Actor *self);
void Frongel_Variant1_JumpAlongWithPlayer(Actor *self);
void Frongel_Variant1_HopAndTurnAround(Actor *self);
void Frongel_Variant1_BlockPlayerSideways(Actor *self);
void Frongel_Variant1_FallToFloor(Actor *self);
void Frongel_Variant1_PauseBeforeLeap(Actor *self);
void Frongel_Variant1_LeapUp(Actor *self);
void Frongel_Variant1_HopTowardPlayer(Actor *self);
void Frongel_Variant1_KnockedBack(Actor *self);
void Frongel_Variant1_KnockedOutOfAir(Actor *self);

/* 0x8010115C in DAT/ST4ET.BIN */
ActorFunc g_frongelVariant1States[] = {
    Frongel_Variant1_Init,
    Frongel_Variant1_RunStep,
    Frongel_Variant1_RunCarriedStep,
    Frongel_Variant1_Die,
};

/* 0x8010116C in DAT/ST4ET.BIN */
ActorFunc g_frongelVariant1Steps[] = {
    Frongel_Variant1_ChooseStartStep,     Frongel_Variant1_WaitForPlayer,    Frongel_Variant1_HopAlongPath,
    Frongel_Variant1_JumpAlongWithPlayer, Frongel_Variant1_HopAndTurnAround, Frongel_Variant1_BlockPlayerSideways,
    Frongel_Variant1_FallToFloor,         Frongel_Variant1_PauseBeforeLeap,  Frongel_Variant1_LeapUp,
    Frongel_Variant1_HopTowardPlayer,     Frongel_Variant1_KnockedBack,      Frongel_Variant1_KnockedOutOfAir,
};

void Frongel_MandaRuins_Init(Actor *self);
void Frongel_MandaRuins_RunStep(Actor *self);
void Frongel_MandaRuins_RunCarriedStep(Actor *self);
void Frongel_MandaRuins_Explode(Actor *self);

/* 0x8010515C */
ActorFunc g_frongelMandaRuinsStates[] = {
    Frongel_MandaRuins_Init,
    Frongel_MandaRuins_RunStep,
    Frongel_MandaRuins_RunCarriedStep,
    Frongel_MandaRuins_Explode,
};

void Frongel_MandaRuins_Carried(Actor *self);
void Frongel_MandaRuins_FallAfterThrow(Actor *self);

/* 0x80105198 */
ActorFunc g_frongelMandaRuinsCarriedSteps[] = {
    Frongel_MandaRuins_Carried,
    Frongel_MandaRuins_FallAfterThrow,
};

/* JP 0x801051A0; US 0x801051B4 in DAT/ST13T.BIN */
int16_t g_unusedFrongelMandaRuinsThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x80107DD8 in DAT/ST12T.BIN */
ActorFunc g_frongelVariant1CarriedSteps[] = {
    Frongel_Carried,
    Frongel_FallAfterThrow,
};

/* 0x80107DE0 in DAT/ST12T.BIN */
int16_t g_unusedFrongelVariant1ThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

void Frongel_MandaRuins_StopMoving(Actor *self);
void Frongel_MandaRuins_WaitForPlayer(Actor *self);
void Frongel_MandaRuins_HopTowardPlayer(Actor *self);
void Frongel_MandaRuins_JumpHigh(Actor *self);
void Frongel_MandaRuins_RollTowardPlayer(Actor *self);
void Frongel_MandaRuins_JumpToLinkedActor(Actor *self);
void Frongel_MandaRuins_FallToFloor(Actor *self);
void Frongel_MandaRuins_WaitWhileSignaled(Actor *self);
void Frongel_MandaRuins_LeapUp(Actor *self);
void Frongel_MandaRuins_KnockedBack(Actor *self);
void Frongel_MandaRuins_KnockedOutOfAir(Actor *self);

/* 0x8010516C */
ActorFunc g_frongelMandaRuinsSteps[] = {
    Frongel_MandaRuins_StopMoving,  Frongel_MandaRuins_WaitForPlayer,     Frongel_MandaRuins_HopTowardPlayer,
    Frongel_MandaRuins_JumpHigh,    Frongel_MandaRuins_RollTowardPlayer,  Frongel_MandaRuins_JumpToLinkedActor,
    Frongel_MandaRuins_FallToFloor, Frongel_MandaRuins_WaitWhileSignaled, Frongel_MandaRuins_LeapUp,
    Frongel_MandaRuins_KnockedBack, Frongel_MandaRuins_KnockedOutOfAir,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_frongel_manda_ruins_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_frongelVariant1CarriedSteps, sizeof(g_frongelVariant1CarriedSteps)},
    {"DAT/ST12T.BIN", (void *)&g_frongelVariant1States, sizeof(g_frongelVariant1States)},
    {"DAT/ST12T.BIN", (void *)&g_frongelVariant1Steps, sizeof(g_frongelVariant1Steps)},
    {"DAT/ST12T.BIN", (void *)&g_unusedFrongelVariant1ThrowData, sizeof(g_unusedFrongelVariant1ThrowData)},
    {"DAT/ST13T.BIN", (void *)&g_frongelMandaRuinsCarriedSteps, sizeof(g_frongelMandaRuinsCarriedSteps)},
    {"DAT/ST13T.BIN", (void *)&g_frongelMandaRuinsStates, sizeof(g_frongelMandaRuinsStates)},
    {"DAT/ST13T.BIN", (void *)&g_frongelMandaRuinsSteps, sizeof(g_frongelMandaRuinsSteps)},
    {"DAT/ST13T.BIN", (void *)&g_frongelVariant1CarriedSteps, sizeof(g_frongelVariant1CarriedSteps)},
    {"DAT/ST13T.BIN", (void *)&g_frongelVariant1States, sizeof(g_frongelVariant1States)},
    {"DAT/ST13T.BIN", (void *)&g_frongelVariant1Steps, sizeof(g_frongelVariant1Steps)},
    {"DAT/ST13T.BIN", (void *)&g_unusedFrongelMandaRuinsThrowData, sizeof(g_unusedFrongelMandaRuinsThrowData)},
    {"DAT/ST13T.BIN", (void *)&g_unusedFrongelVariant1ThrowData, sizeof(g_unusedFrongelVariant1ThrowData)},
    {"DAT/ST14T.BIN", (void *)&g_frongelVariant1CarriedSteps, sizeof(g_frongelVariant1CarriedSteps)},
    {"DAT/ST14T.BIN", (void *)&g_frongelVariant1States, sizeof(g_frongelVariant1States)},
    {"DAT/ST14T.BIN", (void *)&g_frongelVariant1Steps, sizeof(g_frongelVariant1Steps)},
    {"DAT/ST14T.BIN", (void *)&g_unusedFrongelVariant1ThrowData, sizeof(g_unusedFrongelVariant1ThrowData)},
    {"DAT/ST4ET.BIN", (void *)&g_frongelVariant1CarriedSteps, sizeof(g_frongelVariant1CarriedSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_frongelVariant1States, sizeof(g_frongelVariant1States)},
    {"DAT/ST4ET.BIN", (void *)&g_frongelVariant1Steps, sizeof(g_frongelVariant1Steps)},
    {"DAT/ST4ET.BIN", (void *)&g_unusedFrongelVariant1ThrowData, sizeof(g_unusedFrongelVariant1ThrowData)},
    {0},
};
