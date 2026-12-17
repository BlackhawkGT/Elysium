#include "bal_kacche_callbacks.h"
#include "entity_helpers.h"
#include "state_tables.h"
#include "scalar_types.h"

void BalKacche_Sleeper_Init(Actor *self);
void BalKacche_Sleeper_RunStep(Actor *self);
void BalKacche_Sleeper_WaitThenApproach(Actor *self);
void BalKacche_Sleeper_SpraySpores(Actor *self);
void BalKacche_Sleeper_ChargeAtPlayer(Actor *self);
void BalKacche_Sleeper_ReturnHomeAndSleep(Actor *self);
void BalKacche_RecoverFromStun(Actor *self);
void BalKacche_Sleeper_Die(Actor *self);

/* 0x800F8C60 in DAT/ST55T.BIN */
ActorFunc g_balKaccheSleeperStates[] = {
    BalKacche_Sleeper_Init,
    BalKacche_Sleeper_RunStep,
    RemoveActorState,
};

/* 0x800F8C6C in DAT/ST55T.BIN */
ActorFunc g_balKaccheSleeperSteps[] = {
    BalKacche_Sleeper_WaitThenApproach,   BalKacche_Sleeper_SpraySpores, BalKacche_Sleeper_ChargeAtPlayer,
    BalKacche_Sleeper_ReturnHomeAndSleep, BalKacche_RecoverFromStun,     BalKacche_Sleeper_Die,
};

void BalKacche_Patroller_Init(Actor *self);
void BalKacche_Patroller_RunStep(Actor *self);

/* 0x80100B44 in DAT/ST27T.BIN */
ActorFunc g_balKacchePatrollerStates[] = {
    BalKacche_Patroller_Init,
    BalKacche_Patroller_RunStep,
    RemoveActorState,
};

/* 0x80100B70 in DAT/ST27T.BIN */
uint8_t g_balKacchePatrollerStatsPairs[4] = {
    0,
    1,
    1,
    0,
};

/* 0x80106C5C in DAT/ST28T.BIN */
CollisionCylinder g_balKaccheSleeperExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_bal_kacche_license_test_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_balKacchePatrollerStates, sizeof(g_balKacchePatrollerStates)},
    {"DAT/ST27T.BIN", (void *)&g_balKacchePatrollerStatsPairs, sizeof(g_balKacchePatrollerStatsPairs)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheSleeperExtraCollisionShapes, sizeof(g_balKaccheSleeperExtraCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheSleeperStates, sizeof(g_balKaccheSleeperStates)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheSleeperSteps, sizeof(g_balKaccheSleeperSteps)},
    {"DAT/ST34T.BIN", (void *)&g_balKacchePatrollerStates, sizeof(g_balKacchePatrollerStates)},
    {"DAT/ST34T.BIN", (void *)&g_balKacchePatrollerStatsPairs, sizeof(g_balKacchePatrollerStatsPairs)},
    {"DAT/ST42T.BIN", (void *)&g_balKacchePatrollerStates, sizeof(g_balKacchePatrollerStates)},
    {"DAT/ST42T.BIN", (void *)&g_balKacchePatrollerStatsPairs, sizeof(g_balKacchePatrollerStatsPairs)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheSleeperExtraCollisionShapes, sizeof(g_balKaccheSleeperExtraCollisionShapes)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheSleeperStates, sizeof(g_balKaccheSleeperStates)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheSleeperSteps, sizeof(g_balKaccheSleeperSteps)},
    {0},
};
