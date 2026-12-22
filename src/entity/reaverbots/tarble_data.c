#include "collision_shape.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_steps.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "tarble_steps.h"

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

/* 0x80107AE8 in DAT/ST12T.BIN */
CollisionCylinder g_tarbleExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x80105078 */
uint8_t g_unusedTarbleBytes[32] = {
    64, 48, 96, 48, 96, 48, 64, 48, 64, 48, 96, 48, 96, 48, 64, 48,
    0,  32, 0,  32, 96, 32, 64, 32, 32, 48, 32, 48, 32, 0,  32, 0,
};
