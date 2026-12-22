#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "juraid.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void Juraid_Init(Actor *self);
void Juraid_RunStep(Actor *self);
void Juraid_RunDefeatSequence(Actor *self);
void Juraid_PatrolUntilPlayerNear(Actor *self);
void Juraid_ChasePlayer(Actor *self);
void Juraid_TurnAround(Actor *self);
void Juraid_TurnToDirection(Actor *self);
void Juraid_SpinAttack(Actor *self);
void Juraid_FallAndBounce(Actor *self);
void Juraid_StopAndTurnAway(Actor *self);
void Juraid_BreakApartWhenHit(Actor *self);
void Juraid_StayBrokenUntilDefeated(Actor *self);
void Juraid_StartTurnAround(Actor *self);
void Juraid_SkidWhileTurning(Actor *self);
void Juraid_FinishTurnAndSpeedUp(Actor *self);
void Juraid_BrakeAndResume(Actor *self);
void Juraid_StartSpinAttack(Actor *self);
void Juraid_BrakeBeforeSpin(Actor *self);
void Juraid_SpinAndSkid(Actor *self);
void Juraid_RecoverFromSpin(Actor *self);
void Juraid_RunOffAfterSpin(Actor *self);
void Juraid_StopAndPlayAnimation7(Actor *self);
void Juraid_WaitForAnimationEnd(Actor *self);
void Juraid_BreakApart(Actor *self);
void Juraid_StartDefeat(Actor *self);
void Juraid_SpawnModelAtRandomPart(Actor *self);
void Juraid_DropPickupsAndRemove(Actor *self);

/* 0x800F5428 in DAT/ST21T.BIN */
ActorFunc g_juraidStates[] = {
    Juraid_Init,
    Juraid_RunStep,
    Juraid_RunDefeatSequence,
    DoNothing,
};

/* 0x800F5438 in DAT/ST21T.BIN */
ActorFunc g_juraidSteps[] = {
    Juraid_PatrolUntilPlayerNear, Juraid_ChasePlayer,       Juraid_TurnAround,
    Juraid_TurnToDirection,       Juraid_SpinAttack,        Juraid_FallAndBounce,
    Juraid_StopAndTurnAway,       Juraid_BreakApartWhenHit, Juraid_StayBrokenUntilDefeated,
};

/* 0x800F5480 in DAT/ST21T.BIN */
ActorFunc g_juraidTurnAroundPhases[] = {
    Juraid_StartTurnAround,      Juraid_SwingAround,    Juraid_SkidWhileTurning,
    Juraid_FinishTurnAndSpeedUp, Juraid_BrakeAndResume,
};

/* 0x800F54A0 in DAT/ST21T.BIN */
ActorFunc g_juraidSpinAttackPhases[] = {
    Juraid_StartSpinAttack, Juraid_BrakeBeforeSpin, Juraid_SpinAndSkid,
    Juraid_RecoverFromSpin, Juraid_BrakeAndResume,  Juraid_RunOffAfterSpin,
};

/* 0x800F54E4 in DAT/ST21T.BIN */
ActorFunc g_juraidBreakApartPhases[] = {
    Juraid_StopAndPlayAnimation7,
    Juraid_WaitForAnimationEnd,
    Juraid_FallToGround,
    Juraid_BreakApart,
};

/* 0x800F54F4 in DAT/ST21T.BIN */
ActorFunc g_juraidDefeatSteps[] = {
    Juraid_StartDefeat,
    Juraid_SpawnModelAtRandomPart,
    Juraid_DropPickupsAndRemove,
};

void Juraid_RunStraight(Actor *self);
void Juraid_SteerTowardPlayer(Actor *self);
void Juraid_StartTurnToDirection(Actor *self);
void Juraid_SkidToDirection(Actor *self);

/* 0x800F5468 in DAT/ST21T.BIN */
ActorFunc g_juraidChasePhases[] = {
    Juraid_RunStraight,
    Juraid_SteerTowardPlayer,
};

/* 0x800F5494 in DAT/ST21T.BIN */
ActorFunc g_juraidTurnToDirectionPhases[] = {
    Juraid_StartTurnToDirection,
    Juraid_PivotToDirection,
    Juraid_SkidToDirection,
};

/* 0x800F541C in DAT/ST21T.BIN */
CollisionShape g_juraidCollisionShape = { -128, 128, -64, 0, -128, 128 };

/* 0x800F5470 in DAT/ST21T.BIN */
uint16_t g_juraidTurnDelays[8] = {
    15, 18, 15, 12, 15, 18, 15, 23,
};

/* 0x800F54B8 in DAT/ST21T.BIN */
signed char g_juraidRunDurations[16] = {
    30, 45, 30, 15, 30, 45, 30, 15, 15, 30, 45, 30, 15, 30, 45, 30,
};

/* 0x800F54DC in DAT/ST21T.BIN */
signed char g_juraidSpinAngles[8] = {
    0, -32, 0, -64, 0, -64, 0, -32,
};

/* 0x800F5500 in DAT/ST21T.BIN */
uint8_t g_juraidWallHeadings[16] = {
    0, 192, 64, 0, 128, 160, 96, 0, 0, 224, 32, 0, 0, 0, 0, 0,
};

/* 0x800F5510 in DAT/ST21T.BIN */
int16_t g_juraidUnitPositions[8] = {
    -20, -128, -34, 0, 20, -128, -34, 0,
};

void Juraid_CircleUntilPlayerNear(Actor *self);
void Juraid_SkidTowardPlayer(Actor *self);
void Juraid_LeapForward(Actor *self);

/* 0x800F545C in DAT/ST21T.BIN */
ActorFunc g_juraidPatrolPhases[] = {
    Juraid_CircleUntilPlayerNear,
    Juraid_SkidTowardPlayer,
    Juraid_LeapForward,
};
