#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "horokko_state2.h"
#include "state_tables.h"

void Horokko_StartCircling(Actor *self);
void Horokko_CirclePlayer(Actor *self);
void Horokko_MoveAroundPartner(Actor *self);
void Horokko_AbandonedMine_MoveAroundPartner(Actor *self);
void Horokko_State2_Step3(Actor *self);
void Horokko_ShakeThenLunge(Actor *self);
void Horokko_JumpAtPlayer(Actor *self);
void Horokko_Fall(Actor *self);
void Golbesh_TurnToHeadingThenMove(Actor *self);
void Golbesh_MoveForwardUntilBlocked(Actor *self);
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
    Golbesh_TurnToHeadingThenMove,
    Golbesh_MoveForwardUntilBlocked,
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
void Golbesh_FlyAfterThrow(Actor *self);

/* 0x8010345C in DAT/ST2FT.BIN */
/* 0x800F0C48 in DAT/ST0DT.BIN */
ActorFunc g_horokkoCarriedSteps[2] = {
    Horokko_Carried,
    Golbesh_FlyAfterThrow,
};

/* 0x800F0C50 in DAT/ST0DT.BIN */
int16_t g_unusedHorokkoThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800F0BA0 in DAT/ST0DT.BIN */
signed char g_horokkoHomeTurnRates[16] = {
    0, 32, 0, 32, 96, 32, 64, 32, 32, 48, 32, 48, 32, 0, 32, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_horokko_2_data[] = {
    {"DAT/ST0DT.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST0DT.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST10T.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST22T.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoCarriedSteps, sizeof(g_horokkoCarriedSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoFightSteps, sizeof(g_horokkoFightSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoHomeTurnRates, sizeof(g_horokkoHomeTurnRates)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoRiseSteps, sizeof(g_horokkoRiseSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_unusedHorokkoThrowData, sizeof(g_unusedHorokkoThrowData)},
    {0},
};
