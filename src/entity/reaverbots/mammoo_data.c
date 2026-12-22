#include "collision_shape.h"
#include "entity_helpers.h"
#include "game_globals.h"
#include "mammoo_charger_states.h"
#include "mammoo_pits_states.h"
#include "mammoo_pits_steps.h"
#include "mammoo_variant4_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void Mammoo_Variant3_RemoveActor(struct Actor *self);
void Mammoo_Variant0_Init(Actor *self);
void Mammoo_Variant0_RunStep(Actor *self);
void Mammoo_Variant0_WaitForPlayer(Actor *self);
void Mammoo_Variant0_BurstOutOfGround(Actor *self);
void Mammoo_Variant0_PauseThenChooseMove(Actor *self);
void Mammoo_Variant0_TurnAndWander(Actor *self);
void Mammoo_Variant0_ChargeAtPlayer(Actor *self);
void Mammoo_Variant0_RecoilFromWall(Actor *self);
void Mammoo_Variant0_FallToFloor(Actor *self);
void Mammoo_Variant0_SlowToStop(Actor *self);
void Mammoo_Variant0_Stagger(Actor *self);
void Mammoo_Die(Actor *self);
void Mammoo_Variant0_RecoilThenTurnAway(Actor *self);
void Mammoo_Variant0_TurnAroundAndRun(Actor *self);
void Mammoo_Variant0_MoveAroundNeighbor(Actor *self);
void Mammoo_Variant1_SlideInAndRunOff(Actor *self);

/* 0x800FE660 in DAT/ST2DT.BIN */
ActorFunc g_mammooVariant0States[] = {
    Mammoo_Variant0_Init,
    Mammoo_Variant0_RunStep,
    RemoveActorState,
};

/* 0x800FE698 in DAT/ST2DT.BIN */
ActorFunc g_mammooVariant0Steps[] = {
    Mammoo_Variant0_WaitForPlayer,
    Mammoo_Variant0_BurstOutOfGround,
    Mammoo_Variant0_PauseThenChooseMove,
    Mammoo_Variant0_TurnAndWander,
    Mammoo_Variant0_ChargeAtPlayer,
    Mammoo_Variant0_RecoilFromWall,
    Mammoo_Variant0_FallToFloor,
    Mammoo_Variant0_SlowToStop,
    Mammoo_Variant0_Stagger,
    Mammoo_Die,
    Mammoo_Variant0_RecoilThenTurnAway,
    Mammoo_Variant0_TurnAroundAndRun,
    Mammoo_Variant0_MoveAroundNeighbor,
};

/* 0x800FE6CC in DAT/ST2DT.BIN */
ActorFunc g_mammooVariant1Steps[] = {
    Mammoo_Variant1_SlideInAndRunOff,
    Mammoo_Die,
};

void Mammoo_Variant3_WaitUntilWoken(Actor *self);
void Mammoo_Variant3_WakeAndCry(Actor *self);
void Mammoo_Variant3_StandStill(Actor *self);
void Mammoo_CalincaRuinsPits_Init(Actor *self);
void Mammoo_CalincaRuinsPits_PauseThenChooseMove(Actor *self);
void Mammoo_CalincaRuinsPits_TurnAndWander(Actor *self);
void Mammoo_CalincaRuinsPits_ChargeAtPlayer(Actor *self);
void Mammoo_CalincaRuinsPits_RecoilFromWall(Actor *self);
void Mammoo_CalincaRuinsPits_Fall(Actor *self);
void Mammoo_CalincaRuinsPits_SkidToStop(Actor *self);
void Mammoo_CalincaRuinsPits_Die(Actor *self);
void Mammoo_CalincaRuinsPits_RecoilThenTurnAway(Actor *self);
void Mammoo_CalincaRuinsPits_FillPit(Actor *self);
void Mammoo_CalincaRuinsPits_LungeWhenHit(Actor *self);
void Mammoo_CalincaRuinsPits_StayInPit(Actor *self);
void Mammoo_CalincaRuinsPits_WalkOutOfCorner(Actor *self);

/* 0x800FCDF0 in DAT/ST1D01T.BIN */
ActorFunc g_mammooVariant3Steps[] = {
    Mammoo_Variant3_WaitUntilWoken,
    Mammoo_Variant3_WakeAndCry,
    Mammoo_Variant3_StandStill,
};

/* 0x80103768 */
ActorFunc g_mammooPitsStates[] = {
    Mammoo_CalincaRuinsPits_Init,
    Mammoo_CalincaRuinsPits_RunStep,
    RemoveActorState,
};

/* 0x80103774 */
ActorFunc g_mammooPitsSteps[] = {
    Mammoo_CalincaRuinsPits_PauseThenChooseMove,
    Mammoo_CalincaRuinsPits_TurnAndWander,
    Mammoo_CalincaRuinsPits_ChargeAtPlayer,
    Mammoo_CalincaRuinsPits_RecoilFromWall,
    Mammoo_CalincaRuinsPits_Fall,
    Mammoo_CalincaRuinsPits_SkidToStop,
    Mammoo_CalincaRuinsPits_Stagger,
    Mammoo_CalincaRuinsPits_Die,
    Mammoo_CalincaRuinsPits_RecoilThenTurnAway,
    Mammoo_CalincaRuinsPits_TurnAroundAndRun,
    Mammoo_CalincaRuinsPits_MoveAroundLinkedEntity,
    Mammoo_CalincaRuinsPits_FillPit,
    Mammoo_CalincaRuinsPits_PauseThenChooseMove,
    Mammoo_CalincaRuinsPits_LungeWhenHit,
    Mammoo_CalincaRuinsPits_StayInPit,
    Mammoo_CalincaRuinsPits_WalkOutOfCorner,
};

void Mammoo_Variant4_Init(Actor *self);
void Mammoo_Variant4_RunStep(Actor *self);
void Mammoo_RemoveActorState();

/* 0x800FCCD8 in DAT/ST1D01T.BIN */
ActorFunc g_mammooVariant4States[] = {
    Mammoo_Variant4_Init,
    Mammoo_Variant4_RunStep,
    Mammoo_RemoveActorState,
};

void Mammoo_Variant3_Init(Actor *self);
void Mammoo_Variant3_RunStep(Actor *self);

/* 0x800FCDE4 in DAT/ST1D01T.BIN */
ActorFunc g_mammooVariant3States[] = {
    Mammoo_Variant3_Init,
    Mammoo_Variant3_RunStep,
    Mammoo_Variant3_RemoveActor,
};

/* 0x801037B4 */
int16_t g_mammooPitsStartSpots[10] = {
    -2048, 2048, 1536, 2048, 2048, 2560, 2048, -2048, 3584, 0,
};

/* 0x801037C8 */
CollisionShape g_mammooPitsCollisionShape = { -128, 128, -352, 0, -184, 184 };

/* 0x801037D4 */
int16_t g_mammooPitsX[4] = {
    -2048,
    2048,
    2048,
    0,
};

/* 0x801037DC */
int16_t g_mammooPitsZ[4] = {
    2048,
    2048,
    -2048,
    0,
};

/* 0x80104280 */
uint32_t g_mammooPitsStartSpotIndex = 0;

/* 0x80104284 */
uint8_t g_mammooPitsModelVariant = 0;

/* 0x800FCDFC */
CollisionShape g_mammooVariant3CollisionShape = { -255, 255, -512, -32, -255, 255 };

void Mammoo_Variant4_WaitAtHome(Actor *self);
void Mammoo_Variant4_StartRun(Actor *self);
void Mammoo_Variant4_CryThenRunHome(Actor *self);
void Mammoo_Variant4_RunHome(Actor *self);
void Mammoo_Variant4_TurnBackHome(Actor *self);

/* 0x800FE6D4 in DAT/ST2DT.BIN */
ActorFunc g_mammooVariant4Steps[] = {
    Mammoo_Variant4_WaitAtHome,     Mammoo_Variant4_StartRun,
    Mammoo_Variant4_RunOut,         Mammoo_Variant4_TurnTowardHome,
    Mammoo_Variant4_CryThenRunHome, Mammoo_Variant4_RunHome,
    Mammoo_Variant4_TurnBackHome,   Mammoo_Die,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_mammoo_data[] = {
    {"DAT/ST2FT.BIN", &g_mammooPitsModelVariant, sizeof(g_mammooPitsModelVariant)},
    {"DAT/ST2FT.BIN", &g_mammooPitsStartSpotIndex, sizeof(g_mammooPitsStartSpotIndex)},
    {0},
};
