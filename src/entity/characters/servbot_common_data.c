#include "entity_helpers.h"
#include "golbesh_steps.h"
#include "state_tables.h"
#include "servbot_carried_callbacks.h"
#include "servbot_shooter_steps.h"
#include "collision_shape.h"
#include "servbot_common_callbacks.h"

void Servbot_Common_RunCarriedStep(Actor *self);
void Servbot_Common_Init(Actor *self);
void Servbot_Common_RunStep(Actor *self);
void Servbot_Common_WatchPlayer(Actor *self);
void Servbot_Common_HopUp(Actor *self);
void Servbot_Shooter_Init(Actor *self);
void Servbot_Shooter_RunStep(Actor *self);
void Servbot_Shooter_GuardHome(Actor *self);
void Servbot_Shooter_WalkBackHome(Actor *self);
void Servbot_Shooter_RunChargePhases(Actor *self);
void Servbot_Shooter_LobShotsInPlace(Actor *self);
void Servbot_Common_DoNothing(Actor *self);
void Servbot_Common_DoNothing2(Actor *self);
void Servbot_Shooter_FallBackward(Actor *self);
void Servbot_Shooter_FallForward(Actor *self);
void Servbot_Shooter_LieStunned(Actor *self);
void Servbot_Shooter_RunCarriedPhases(Actor *self);
void Servbot_Shooter_FlankThenWalkHome(Actor *self);

/* 0x800F93A0 in DAT/ST2901T.BIN */
ActorFunc g_servbotCommonStates[] = {
    Servbot_Common_Init,
    Servbot_Common_RunStep,
    Servbot_Common_RunCarriedStep,
};

/* 0x800F9414 in DAT/ST2901T.BIN */
ActorFunc g_servbotCommonWatchThenHopPhases[] = {
    Servbot_Common_WatchPlayer,
    Servbot_Common_HopUp,
};

/* 0x80106754 */
ActorFunc g_servbotShooterStates[] = {
    Servbot_Shooter_Init,
    Servbot_Shooter_RunStep,
    RemoveActorState,
};

/* 0x80106760 */
ActorFunc g_servbotShooterSteps[] = {
    Servbot_Shooter_GuardHome,        Servbot_Shooter_WalkBackHome,      Servbot_Shooter_RunChargePhases,
    Servbot_Shooter_LobShotsInPlace,  Servbot_Common_DoNothing,          Servbot_Common_DoNothing2,
    Servbot_Shooter_FallBackward,     Servbot_Shooter_FallForward,       Servbot_Shooter_LieStunned,
    Servbot_Shooter_RunCarriedPhases, Servbot_Shooter_FlankThenWalkHome,
};

void Servbot_Shooter_StartCharge(Actor *self);
void Servbot_Shooter_ChargeTowardPlayer(Actor *self);
void Servbot_Shooter_LobShots(Actor *self);
void Servbot_Shooter_FlankTarget(Actor *self);

/* 0x800F941C in DAT/ST2901T.BIN */
ActorFunc g_servbotCommonCarriedSteps[] = {
    Servbot_Common_Carried,
    Servbot_Common_FallAfterThrow,
};

/* 0x8010678C */
ActorFunc g_servbotShooterChargePhases[] = {
    Servbot_Shooter_StartCharge,
    Servbot_Shooter_ChargeTowardPlayer,
    Servbot_Shooter_LobShots,
    Servbot_Shooter_FlankTarget,
};

/* 0x8010679C */
ActorFunc g_servbotShooterCarriedPhases[] = {
    Servbot_Shooter_Carried,
    Servbot_BounceAfterThrow,
};

/* 0x800F9404 in DAT/ST2901T.BIN */
unsigned char g_servbotLyingTimes[16] = {
    45, 30, 45, 30, 45, 15, 30, 45, 45, 30, 45, 15, 45, 30, 45, 30,
};

/* 0x80106740 */
CollisionCylinder g_servbotShooterExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x8010674C */
ServbotHomeSide g_servbotHomeSides[2] = {
    { 256, 256 },
    { -256, 256 },
};
