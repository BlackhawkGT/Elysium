#include "game_globals.h"
#include "golbesh_steps.h"
#include "state_tables.h"
#include "tarble_steps.h"

#include "game_functions.h"
#include "entity.h"
void Tarble_RunLiftedSteps(Actor *self);
void Tarble_Init(Actor *self);
void Tarble_RunLungerSteps(Actor *self);
void Tarble_RunShooterSteps(Actor *self);
void Tarble_Die(Actor *self);
void Tarble_LungerHalt(Actor *self);
void Tarble_LungerWatchForPlayer(Actor *self);
void Tarble_SpinHopTowardPlayer(Actor *self);
void Tarble_CrouchAndJump(Actor *self);
void Tarble_LungeUntilWall(Actor *self);
void Tarble_LieStunned(Actor *self);
void Tarble_GetUp(Actor *self);
void Tarble_StandIdle(Actor *self);
void Tarble_FallToFloor(Actor *self);
void Tarble_FlipFromHit(Actor *self);
void Tarble_ShooterHalt(Actor *self);
void Tarble_ShooterWatchForPlayer(Actor *self);
void Tarble_ShootAtPlayer(Actor *self);
void Tarble_HopToFacePlayer(Actor *self);
void Tarble_SmallHopToFacePlayer(Actor *self);
void Tarble_ShooterFlinch(Actor *self);

/* 0x80107B14 in DAT/ST12T.BIN */
ActorFunc g_tarbleStates[] = {
    Tarble_Init, Tarble_RunLungerSteps, Tarble_RunShooterSteps, Tarble_RunLiftedSteps, Tarble_Die,
};

/* 0x80107B28 in DAT/ST12T.BIN */
ActorFunc g_tarbleLungerSteps[] = {
    Tarble_LungerHalt,
    Tarble_LungerWatchForPlayer,
    Tarble_SpinHopTowardPlayer,
    Tarble_CrouchAndJump,
    Tarble_LungeUntilWall,
    Tarble_LieStunned,
    Tarble_GetUp,
    Tarble_StandIdle,
    Tarble_FallToFloor,
    Tarble_FlipFromHit,
};

/* 0x80107B50 in DAT/ST12T.BIN */
ActorFunc g_tarbleShooterSteps[] = {
    Tarble_ShooterHalt,     Tarble_ShooterWatchForPlayer, Tarble_ShootAtPlayer,
    Tarble_HopToFacePlayer, Tarble_SmallHopToFacePlayer,  Tarble_ShooterFlinch,
};

void Tarble_HeldByPlayer(Actor *self);
void Tarble_FallAfterThrow(Actor *self);

/* 0x80107B68 in DAT/ST12T.BIN */
ActorFunc g_tarbleLiftedSteps[2] = {
    Tarble_HeldByPlayer,
    Tarble_FallAfterThrow,
};

/* 0x80107B70 in DAT/ST12T.BIN */
int16_t g_unusedTarbleThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_tarble_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_tarbleLiftedSteps, sizeof(g_tarbleLiftedSteps)},
    {"DAT/ST12T.BIN", (void *)&g_tarbleLungerSteps, sizeof(g_tarbleLungerSteps)},
    {"DAT/ST12T.BIN", (void *)&g_tarbleShooterSteps, sizeof(g_tarbleShooterSteps)},
    {"DAT/ST12T.BIN", (void *)&g_tarbleStates, sizeof(g_tarbleStates)},
    {"DAT/ST12T.BIN", (void *)&g_unusedTarbleThrowData, sizeof(g_unusedTarbleThrowData)},
    {"DAT/ST13T.BIN", (void *)&g_tarbleLiftedSteps, sizeof(g_tarbleLiftedSteps)},
    {"DAT/ST13T.BIN", (void *)&g_tarbleLungerSteps, sizeof(g_tarbleLungerSteps)},
    {"DAT/ST13T.BIN", (void *)&g_tarbleShooterSteps, sizeof(g_tarbleShooterSteps)},
    {"DAT/ST13T.BIN", (void *)&g_tarbleStates, sizeof(g_tarbleStates)},
    {"DAT/ST13T.BIN", (void *)&g_unusedTarbleThrowData, sizeof(g_unusedTarbleThrowData)},
    {"DAT/ST14T.BIN", (void *)&g_tarbleLiftedSteps, sizeof(g_tarbleLiftedSteps)},
    {"DAT/ST14T.BIN", (void *)&g_tarbleLungerSteps, sizeof(g_tarbleLungerSteps)},
    {"DAT/ST14T.BIN", (void *)&g_tarbleShooterSteps, sizeof(g_tarbleShooterSteps)},
    {"DAT/ST14T.BIN", (void *)&g_tarbleStates, sizeof(g_tarbleStates)},
    {"DAT/ST14T.BIN", (void *)&g_unusedTarbleThrowData, sizeof(g_unusedTarbleThrowData)},
    {0},
};
