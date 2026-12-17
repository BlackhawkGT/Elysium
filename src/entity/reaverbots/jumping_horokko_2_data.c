#include "jumping_horokko_callbacks.h"
#include "state_tables.h"
#include "scalar_types.h"

void JumpingHorokko_WaitForFlagThenMove(Actor *self);
void JumpingHorokko_DropToFloor(Actor *self);
void JumpingHorokko_WaitForFlagThenStart(Actor *self);
void JumpingHorokko_StartCircling(Actor *self);
void JumpingHorokko_CirclePlayer(Actor *self);
void Horokko_AbandonedMine_MoveAroundPartner(Actor *self);
void JumpingHorokko_TurnAwayFromWall(Actor *self);
void Horokko_State2_Step3(Actor *self);
void JumpingHorokko_ShakeThenLunge(Actor *self);
void JumpingHorokko_LeapAtPlayer(Actor *self);
void JumpingHorokko_Fall(Actor *self);
void Golbesh_TurnToHeadingThenMove(Actor *self);
void JumpingHorokko_MoveUntilWall(Actor *self);
void JumpingHorokko_ReturnHome(Actor *self);
void JumpingHorokko_WaitForFlagThenCircle(Actor *self);
void JumpingHorokko_Flinch(Actor *self);
void JumpingHorokko_KnockedBack(Actor *self);
void JumpingHorokko_PushedBack(Actor *self);
void JumpingHorokko_AttackPlayer(Actor *self);

/* 0x801009DC in DAT/ST0FT.BIN */
ActorFunc g_jumpingHorokkoFightSteps[] = {
    JumpingHorokko_WaitForFlagThenMove,
    JumpingHorokko_DropToFloor,
    JumpingHorokko_WaitForFlagThenStart,
    JumpingHorokko_StartCircling,
    JumpingHorokko_CirclePlayer,
    Horokko_AbandonedMine_MoveAroundPartner,
    JumpingHorokko_TurnAwayFromWall,
    JumpingHorokko_ShakeThenLunge,
    JumpingHorokko_LeapAtPlayer,
    JumpingHorokko_Fall,
    Golbesh_TurnToHeadingThenMove,
    JumpingHorokko_MoveUntilWall,
    JumpingHorokko_ReturnHome,
    JumpingHorokko_WaitForFlagThenCircle,
    JumpingHorokko_Flinch,
    JumpingHorokko_KnockedBack,
    JumpingHorokko_PushedBack,
    JumpingHorokko_AttackPlayer,
};

void JumpingHorokko_Carried(Actor *self);
void Golbesh_FallAfterThrow(Actor *self);

/* 0x80100A34 in DAT/ST0FT.BIN */
ActorFunc g_jumpingHorokkoCarriedSteps[] = {
    JumpingHorokko_Carried,
    Golbesh_FallAfterThrow,
};

/* JP 0x80100A3C; US 0x80100A64 in DAT/ST0FT.BIN */
int16_t g_unusedJumpingHorokkoThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x80100954 in DAT/ST0FT.BIN */
CollisionCylinder g_jumpingHorokkoExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F0288 */
uint8_t g_unusedJumpingHorokkoBytes[16] = {
    30, 45, 30, 15, 30, 1, 15, 30, 15, 30, 1, 30, 30, 15, 45, 30,
};

/* 0x80100980 in DAT/ST0FT.BIN */
signed char g_jumpingHorokkoHomeTurnRates[16] = {
    0, 32, 0, 32, 96, 32, 64, 32, 32, 48, 32, 48, 32, 0, 32, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_jumping_horokko_2_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST0FT.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST0FT.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST28T.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST28T.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST2DT.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST2DT.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST2ET.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST2ET.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST40T.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST40T.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST41T.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST41T.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST42T.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST42T.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoCarriedSteps, sizeof(g_jumpingHorokkoCarriedSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoExtraCollisionShapes, sizeof(g_jumpingHorokkoExtraCollisionShapes)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoFightSteps, sizeof(g_jumpingHorokkoFightSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoHomeTurnRates, sizeof(g_jumpingHorokkoHomeTurnRates)},
    {"DAT/ST4AT.BIN", (void *)&g_unusedJumpingHorokkoBytes, sizeof(g_unusedJumpingHorokkoBytes)},
    {"DAT/ST4AT.BIN", (void *)&g_unusedJumpingHorokkoThrowData, sizeof(g_unusedJumpingHorokkoThrowData)},
    {0},
};
