#include "game_globals.h"
#include "servbot_route_callbacks.h"
#include "state_tables.h"
#include "character_functions.h"
#include "entity_helpers.h"
#include "servbot_tundra_dispatch.h"
#include "scalar_types.h"

void Servbot_WatchForPlayer(Actor *self);
void Servbot_Thrower_ThrowAtPlayer(Actor *self);
void Servbot_Thrower_ReactRandomly(Actor *self);
void Servbot_StartRouteLeg(Actor *self);
void Servbot_PickNextRoutePoint(Actor *self);
void Servbot_TurnAwayFromWall(Actor *self);
void Servbot_PauseAndWatchPlayer(Actor *self);

/* 0x800F0D78 */
ActorFunc g_servbotThrowerSteps[] = {
    Servbot_WatchForPlayer,
    Servbot_Thrower_ThrowAtPlayer,
    Servbot_Thrower_ReactRandomly,
};

/* 0x800F44FC in DAT/ST24T.BIN */
ActorFunc g_servbotRouteSteps[] = {
    Servbot_StartRouteLeg,    Servbot_WalkToRoutePoint,    Servbot_PickNextRoutePoint,
    Servbot_TurnAwayFromWall, Servbot_PauseAndWatchPlayer,
};

void Servbot_Init(Actor *self);
void Servbot_RunStep(Actor *self);
void Servbot_RunCarriedStep(Actor *self);
void Servbot_Carried(Actor *self);
void Servbot_HopAndTurnAtWalls(Actor *self);
void Servbot_SulphurBottom_Init(Actor *self, struct EventScene *scene);
void BonBonne_StartAnimatingAtCueTime1339(Actor *self, EventScene *scene);
void Servbot_CalincaTundra_Init(Actor *self);
void Servbot_CalincaTundra_Variant1_PaceOnPerch(Actor *self);
void Servbot_CalincaTundra_Variant1_JumpAndThrowBomb(Actor *self);
void Servbot_CalincaTundra_Variant1_FallOff(Actor *self);

/* 0x800F457C in DAT/ST24T.BIN */
ActorFunc g_servbotCarriedSteps[] = {
    Servbot_Carried,
    Servbot_HopAndTurnAtWalls,
};

/* 0x800FD4CC in DAT/ST0E01T.BIN */
ActorFunc g_servbotCalincaTundraStates[] = {
    Servbot_CalincaTundra_Init,
    Servbot_BounceThenDisappear,
    RemoveActorState,
};

/* 0x800FD584 in DAT/ST0E01T.BIN */
ActorFunc g_servbotCalincaTundraVariant1Steps[] = {
    Servbot_CalincaTundra_Variant1_PaceOnPerch,
    Servbot_CalincaTundra_Variant1_JumpAndThrowBomb,
    Servbot_CalincaTundra_Variant1_FallOff,
    Servbot_CalincaTundra_Variant1_ThrowBombOnR1,
};

void Servbot_CalincaTundra_Variant1_Init(Actor *self);
void Servbot_CalincaTundra_Variant1_RunStep(Actor *self);
void Servbot_CalincaTundra_RemoveActorState(Actor *self);

/* 0x800F44C0 in DAT/ST24T.BIN */
ActorFunc g_servbotStates[] = {
    Servbot_Init,
    Servbot_RunStep,
    Servbot_RunCarriedStep,
};

/* 0x800F8F4C */
ActorSceneFunc g_servbotSulphurBottomStates[] = {
    Servbot_SulphurBottom_Init,
    BonBonne_StartAnimatingAtCueTime1339,
    RemoveActorState,
};

/* 0x800FD578 in DAT/ST0E01T.BIN */
ActorFunc g_servbotCalincaTundraVariant1States[] = {
    Servbot_CalincaTundra_Variant1_Init,
    Servbot_CalincaTundra_Variant1_RunStep,
    Servbot_CalincaTundra_RemoveActorState,
};

void Servbot_WaitForPlayerInFront(Actor *self);
void Servbot_IdleRandomly(Actor *self);
void Servbot_HoldStill(Actor *self);

/* 0x800FE6F0 */
ActorFunc g_servbotIdleBehaviors[] = {
    Servbot_WaitForPlayerInFront,
    Servbot_IdleRandomly,
    Servbot_HoldStill,
};

void Servbot_Cutscene_RunVariant(Actor *self, EventScene *scene);
void Servbot_Cutscene_Init(Actor *self);

/* 0x801067A4 */
Handler g_servbotCutsceneStates[] = {
    Servbot_Cutscene_Init,
    Servbot_Cutscene_RunVariant,
    RemoveActorState,
};

void Servbot_Ending_Init(Actor *self, void *context);
void Servbot_Ending_RunStep(Actor *self, void *context);
void RemoveActorFromDataState(Actor *self, void *context);

/* 0x800F1F34 */
ActorDataFunc g_servbotEndingStates[3] = {
    Servbot_Ending_Init,
    Servbot_Ending_RunStep,
    RemoveActorFromDataState,
};

/* 0x800F0D94 */
uint8_t g_servbotReactAnimations[4] = {
    5,
    6,
    8,
    10,
};

/* 0x800F0D98 */
uint16_t g_servbotReplaceSounds[4] = {
    0x236,
    0x237,
    0x238,
    0,
};

/* 0x800F4510 in DAT/ST24T.BIN */
uint16_t g_servbotWaitTimes[16] = {
    180, 120, 180, 240, 180, 300, 180, 240, 180, 300, 180, 240, 180, 120, 180, 240,
};

/* 0x800F453C in DAT/ST24T.BIN */
uint8_t g_servbotIdleLookModes[8] = {
    5, 8, 5, 7, 5, 7, 6, 8,
};

/* 0x800F4544 in DAT/ST24T.BIN */
uint16_t g_servbotIdleLookTimes[8] = {
    90, 120, 150, 120, 150, 120, 90, 120,
};

/* 0x800F4554 in DAT/ST24T.BIN */
uint16_t g_servbotIdleHeadTurns[4] = {
    10248,
    51594,
    45964,
    256,
};

/* 0x800FD518 */
int32_t g_servbotBounceSounds[10] = {
    0x293, 0x293, 0x293, 0x293, 0x295, 0x294, 0x296, 0x293, 0x293, 0x293,
};

/* 0x800FD568 */
int32_t g_servbotCrySounds[4] = {
    0x293,
    0x294,
    0x295,
    0x296,
};

/* 0x800FD594 */
int32_t g_servbotThrowSounds[4] = {
    0x29c,
    0x29d,
    0x29e,
    0x29c,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_pokte_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_servbotBounceSounds, sizeof(g_servbotBounceSounds)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraStates, sizeof(g_servbotCalincaTundraStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraVariant1States, sizeof(g_servbotCalincaTundraVariant1States)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraVariant1Steps, sizeof(g_servbotCalincaTundraVariant1Steps)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCrySounds, sizeof(g_servbotCrySounds)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotThrowSounds, sizeof(g_servbotThrowSounds)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotBounceSounds, sizeof(g_servbotBounceSounds)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraStates, sizeof(g_servbotCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraVariant1States, sizeof(g_servbotCalincaTundraVariant1States)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraVariant1Steps, sizeof(g_servbotCalincaTundraVariant1Steps)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCrySounds, sizeof(g_servbotCrySounds)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotThrowSounds, sizeof(g_servbotThrowSounds)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotBounceSounds, sizeof(g_servbotBounceSounds)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraStates, sizeof(g_servbotCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraVariant1States, sizeof(g_servbotCalincaTundraVariant1States)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraVariant1Steps, sizeof(g_servbotCalincaTundraVariant1Steps)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCrySounds, sizeof(g_servbotCrySounds)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotThrowSounds, sizeof(g_servbotThrowSounds)},
    {"DAT/ST24T.BIN", (void *)&g_servbotCarriedSteps, sizeof(g_servbotCarriedSteps)},
    {"DAT/ST24T.BIN", (void *)&g_servbotIdleBehaviors, sizeof(g_servbotIdleBehaviors)},
    {"DAT/ST24T.BIN", (void *)&g_servbotIdleHeadTurns, sizeof(g_servbotIdleHeadTurns)},
    {"DAT/ST24T.BIN", (void *)&g_servbotIdleLookModes, sizeof(g_servbotIdleLookModes)},
    {"DAT/ST24T.BIN", (void *)&g_servbotIdleLookTimes, sizeof(g_servbotIdleLookTimes)},
    {"DAT/ST24T.BIN", (void *)&g_servbotRouteSteps, sizeof(g_servbotRouteSteps)},
    {"DAT/ST24T.BIN", (void *)&g_servbotStates, sizeof(g_servbotStates)},
    {"DAT/ST24T.BIN", (void *)&g_servbotWaitTimes, sizeof(g_servbotWaitTimes)},
    {"DAT/ST28T.BIN", (void *)&g_servbotCutsceneStates, sizeof(g_servbotCutsceneStates)},
    {"DAT/ST2AT.BIN", (void *)&g_servbotReactAnimations, sizeof(g_servbotReactAnimations)},
    {"DAT/ST2AT.BIN", (void *)&g_servbotReplaceSounds, sizeof(g_servbotReplaceSounds)},
    {"DAT/ST2AT.BIN", (void *)&g_servbotThrowerSteps, sizeof(g_servbotThrowerSteps)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotCarriedSteps, sizeof(g_servbotCarriedSteps)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotIdleBehaviors, sizeof(g_servbotIdleBehaviors)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotIdleHeadTurns, sizeof(g_servbotIdleHeadTurns)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotIdleLookModes, sizeof(g_servbotIdleLookModes)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotIdleLookTimes, sizeof(g_servbotIdleLookTimes)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotRouteSteps, sizeof(g_servbotRouteSteps)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotStates, sizeof(g_servbotStates)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotWaitTimes, sizeof(g_servbotWaitTimes)},
    {"DAT/ST4BT.BIN", (void *)&g_servbotSulphurBottomStates, sizeof(g_servbotSulphurBottomStates)},
    {"DAT/ST54T.BIN", (void *)&g_servbotEndingStates, sizeof(g_servbotEndingStates)},
    {0},
};
