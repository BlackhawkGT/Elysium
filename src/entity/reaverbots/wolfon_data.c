#include "state_tables.h"
#include "wolfon_states.h"
#include "entity_helpers.h"

void Wolfon_Init(Actor *self);
void Wolfon_RunStep(Actor *self);
void RemoveActorState(Actor *self);
void Wolfon_WakeWhenPlayerNear(Actor *self);
void Wolfon_RunTowardPlayer(Actor *self);
void Wolfon_RunCirclePhases(Actor *self);
void Wolfon_TurnAwayFromWall(Actor *self);
void Wolfon_KnockedBack(Actor *self);
void Wolfon_FallThenCircle(Actor *self);
void Wolfon_ZigzagAndPounce(Actor *self);
void Wolfon_RestUntilPlayerNear(Actor *self);
void Wolfon_Die(Actor *self);
void Wolfon_LeapAsideAndCircle(Actor *self);
void Wolfon_KeepCirclingInRange(Actor *self);
void Wolfon_TurnOutOfCircle(Actor *self);
void Wolfon_Variant1_Init(Actor *self);
void Wolfon_Variant1_RunScene(Actor *self, EventScene *scene);
void Wolfon_RemoveActorState(Actor *self);

/* 0x800F2E5C in DAT/ST11T.BIN */
ActorFunc g_wolfonStates[3] = {
    Wolfon_Init,
    Wolfon_RunStep,
    RemoveActorState,
};

/* 0x800F2E68 in DAT/ST11T.BIN */
ActorFunc g_wolfonSteps[9] = {
    Wolfon_WakeWhenPlayerNear, Wolfon_RunTowardPlayer,     Wolfon_RunCirclePhases,
    Wolfon_TurnAwayFromWall,   Wolfon_KnockedBack,         Wolfon_FallThenCircle,
    Wolfon_ZigzagAndPounce,    Wolfon_RestUntilPlayerNear, Wolfon_Die,
};

/* 0x800F2E8C in DAT/ST11T.BIN */
ActorFunc g_wolfonCirclePlayerPhases[3] = {
    Wolfon_LeapAsideAndCircle,
    Wolfon_KeepCirclingInRange,
    Wolfon_TurnOutOfCircle,
};

/* 0x800F2EA4 in DAT/ST11T.BIN */
Handler g_wolfonSceneStates[3] = {
    Wolfon_Variant1_Init,
    Wolfon_Variant1_RunScene,
    Wolfon_RemoveActorState,
};

void Wolfon_SaulKada_Init(Actor *self);
void Wolfon_SaulKada_RunStep(Actor *self);
void Wolfon_SaulKada_WakeWhenPlayerNear(Actor *self);
void Wolfon_SaulKada_ReturnToGuardSpot(Actor *self);
void Wolfon_SaulKada_RestUntilPlayerNear(Actor *self);
void Wolfon_SaulKada_ChasePlayer(Actor *self);
void Wolfon_SaulKada_TurnTowardPlayer(Actor *self);
void Wolfon_SaulKada_MoveAroundNeighbor(Actor *self);
void Wolfon_SaulKada_KnockedBack(Actor *self);
void Wolfon_SaulKada_Die(Actor *self);

/* 0x800FB208 in DAT/ST26T.BIN */
ActorFunc g_wolfonSaulKadaStates[] = {
    Wolfon_SaulKada_Init,
    Wolfon_SaulKada_RunStep,
    RemoveActorState,
};

/* 0x800FB214 in DAT/ST26T.BIN */
ActorFunc g_wolfonSaulKadaSteps[] = {
    Wolfon_SaulKada_WakeWhenPlayerNear,  Wolfon_SaulKada_ReturnToGuardSpot,
    Wolfon_SaulKada_RestUntilPlayerNear, Wolfon_SaulKada_ChasePlayer,
    Wolfon_SaulKada_TurnTowardPlayer,    Wolfon_SaulKada_MoveAroundNeighbor,
    Wolfon_SaulKada_KnockedBack,         Wolfon_SaulKada_Die,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_wolfon_data[] = {
    {"DAT/ST1101T.BIN", (void *)&g_wolfonCirclePlayerPhases, sizeof(g_wolfonCirclePlayerPhases)},
    {"DAT/ST1101T.BIN", (void *)&g_wolfonSceneStates, sizeof(g_wolfonSceneStates)},
    {"DAT/ST1101T.BIN", (void *)&g_wolfonStates, sizeof(g_wolfonStates)},
    {"DAT/ST1101T.BIN", (void *)&g_wolfonSteps, sizeof(g_wolfonSteps)},
    {"DAT/ST11T.BIN", (void *)&g_wolfonCirclePlayerPhases, sizeof(g_wolfonCirclePlayerPhases)},
    {"DAT/ST11T.BIN", (void *)&g_wolfonSceneStates, sizeof(g_wolfonSceneStates)},
    {"DAT/ST11T.BIN", (void *)&g_wolfonStates, sizeof(g_wolfonStates)},
    {"DAT/ST11T.BIN", (void *)&g_wolfonSteps, sizeof(g_wolfonSteps)},
    {"DAT/ST26T.BIN", (void *)&g_wolfonSaulKadaStates, sizeof(g_wolfonSaulKadaStates)},
    {"DAT/ST26T.BIN", (void *)&g_wolfonSaulKadaSteps, sizeof(g_wolfonSaulKadaSteps)},
    {0},
};
