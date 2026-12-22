#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "snowlbit_steps.h"
#include "state_tables.h"

void Snowlbit_Init(Actor *self);
void Snowlbit_Fight(Actor *self);
void RemoveActorState(Actor *self);
void Snowlbit_RiseFromSnow(Actor *self);
void Snowlbit_HopTowardPlayer(Actor *self);
void Snowlbit_TurnAndFire(Actor *self);
void Snowlbit_RunCarriedPhases(Actor *self);
void Snowlbit_SinkIntoSnow(Actor *self);
void Snowlbit_HopAway(Actor *self);
void Snowlbit_Stagger(Actor *self);
void Snowlbit_StaggerMidHop(Actor *self);
void Snowlbit_CollapseAndDropPickups(Actor *self);
void Snowlbit_ExplodeAndDropPickups(Actor *self);
void Snowlbit_Held(Actor *self);
void Snowlbit_FlyAfterThrow(Actor *self);
void Snowlbit_JumpOutOfHands(Actor *self);

/* 0x800F2DB0 in DAT/ST11T.BIN */
ActorFunc g_snowlbitStates[3] = {
    Snowlbit_Init,
    Snowlbit_Fight,
    RemoveActorState,
};

/* 0x800F2DBC in DAT/ST11T.BIN */
ActorFunc g_snowlbitFightSteps[10] = {
    Snowlbit_RiseFromSnow,
    Snowlbit_HopTowardPlayer,
    Snowlbit_TurnAndFire,
    Snowlbit_RunCarriedPhases,
    Snowlbit_SinkIntoSnow,
    Snowlbit_HopAway,
    Snowlbit_Stagger,
    Snowlbit_StaggerMidHop,
    Snowlbit_CollapseAndDropPickups,
    Snowlbit_ExplodeAndDropPickups,
};

/* 0x800F2DE4 in DAT/ST11T.BIN */
ActorFunc g_snowlbitCarriedPhases[3] = {
    Snowlbit_Held,
    Snowlbit_FlyAfterThrow,
    Snowlbit_JumpOutOfHands,
};

/* 0x800F9E84 in DAT/ST1001T.BIN */
CollisionCylinder g_snowlbitExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};
