#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "horokko_state2.h"
#include "scalar_types.h"
#include "state_tables.h"

void Horokko_StartCircling(Actor *self);
void Horokko_CirclePlayer(Actor *self);
void Horokko_MoveAroundPartner(Actor *self);
void Horokko_AbandonedMine_MoveAroundPartner(Actor *self);
void JumpingHorokko_TurnAwayFromWall(Actor *self);
void Horokko_State2_Step3(Actor *self);
void Horokko_ShakeThenLunge(Actor *self);
void Horokko_JumpAtPlayer(Actor *self);
void Horokko_Fall(Actor *self);
void Horokko_TurnToHeadingThenMove(Actor *self);
void Horokko_MoveForwardUntilBlocked(Actor *self);
void Horokko_ReturnHome(Actor *self);
void Horokko_Flinch(Actor *self);
void Horokko_KnockedBack(Actor *self);
void Horokko_PushedBack(Actor *self);
void Horokko_AttackPlayer(Actor *self);

/* 0x80103414 in DAT/ST2FT.BIN */
/* 0x800F0C00 in DAT/ST0DT.BIN */
ActorFunc g_horokkoFightSteps[] = {
    Horokko_StartCircling,
    Horokko_CirclePlayer,
    Horokko_MoveAroundPartner,
    Horokko_State2_Step3,
    Horokko_ShakeThenLunge,
    Horokko_JumpAtPlayer,
    Horokko_Fall,
    Horokko_TurnToHeadingThenMove,
    Horokko_MoveForwardUntilBlocked,
    Horokko_ReturnHome,
    Horokko_Flinch,
    Horokko_KnockedBack,
    Horokko_PushedBack,
    Horokko_AttackPlayer,
};

void Horokko_FallToFloor(Actor *self);
void Horokko_TurnTowardHome(Actor *self);

/* 0x8010340C in DAT/ST2FT.BIN */
/* 0x800F0BF8 in DAT/ST0DT.BIN */
ActorFunc g_horokkoRiseSteps[] = {
    Horokko_FallToFloor,
    Horokko_TurnTowardHome,
};

void Horokko_Carried(Actor *self);
void Horokko_FlyAfterThrow(Actor *self);

/* 0x8010345C in DAT/ST2FT.BIN */
/* 0x800F0C48 in DAT/ST0DT.BIN */
ActorFunc g_horokkoCarriedSteps[2] = {
    Horokko_Carried,
    Horokko_FlyAfterThrow,
};

/* 0x800F0C50 in DAT/ST0DT.BIN */
int16_t g_unusedHorokkoThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800F0BA0 in DAT/ST0DT.BIN */
signed char g_horokkoHomeTurnRates[16] = {
    0, 32, 0, 32, 96, 32, 64, 32, 32, 48, 32, 48, 32, 0, 32, 0,
};

void Horokko_Init(Actor *self);
void Horokko_RiseFromGround(Actor *self);
void Horokko_Fight(Actor *self);
void Horokko_RunCarriedSteps(Actor *self);
void Horokko_ExplodeAndDropPickups(Actor *self);
void Horokko_SinkIntoGround(Actor *self);

/* 0x800F0BB0 in DAT/ST0DT.BIN */
ActorFunc g_horokkoStates[] = {
    Horokko_Init,
    Horokko_RiseFromGround,
    Horokko_Fight,
    Horokko_RunCarriedSteps,
    Horokko_ExplodeAndDropPickups,
    Horokko_SinkIntoGround,
};

/* 0x800F0B74 in DAT/ST0DT.BIN */
CollisionCylinder g_horokkoExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F0B80 */
uint8_t g_unusedHorokkoBytes[16] = {
    30, 45, 30, 15, 30, 1, 15, 30, 15, 30, 1, 30, 30, 15, 45, 30,
};

/* 0x800F0BC8 in DAT/ST0DT.BIN */
uint32_t g_horokkoHitFlags[8] = {
    0, 0, 0, 0x1000, 0x6000, 0, 0, 0,
};

/* 0x800F0BE8 in DAT/ST0DT.BIN */
uint8_t g_horokkoModelVariants[8] = {
    2, 1, 0, 4, 3, 5, 0, 0,
};

/* 0x800F0BF0 */
uint8_t g_unusedHorokkoZeroBytes[4] = {
    0,
    0,
    0,
    0,
};

/* 0x800F0BF4 in DAT/ST0DT.BIN */
uint8_t g_horokkoStartModes[4] = {
    0,
    0,
    0,
    0,
};

/* 0x800F0C70 in DAT/ST0DT.BIN */
uint8_t g_horokkoModeSteps[4] = {
    1,
    7,
    9,
    1,
};
