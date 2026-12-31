#include "entity_helpers.h"
#include "koni_states.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void Koni_HeldByPlayer(Actor *self);

/* 0x800FB390 in DAT/ST26T.BIN */
ActorFunc g_koniLiftedPhases[] = {
    Koni_HeldByPlayer,
    Koni_FlyAfterThrow,
};

/* 0x800FB33C in DAT/ST26T.BIN */
CollisionShape g_koniCollisionShape = {
    -80, 80, -192, 0, -80, 80,
};

/* 0x800FB348 in DAT/ST26T.BIN */
CollisionCylinder g_koniExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* 0x800FB3B8 in DAT/ST26T.BIN */
uint16_t g_koniFleeAngles[8] = {
    1024, 512, 256, 128, 65408, 65280, 65024, 64512,
};

/* 0x800FB3E0 in DAT/ST26T.BIN */
uint16_t g_koniWanderAngles[16] = {
    512, 256, 128, 384, 65024, 65280, 65408, 65152, 512, 256, 128, 384, 65024, 65280, 65408, 65152,
};

void Koni_HopInPlace(Actor *self);
void Koni_RunLiftedPhase(Actor *self);
void Koni_Explode(Actor *self);
void Koni_ChaseTarget(Actor *self);
void Koni_FallOffLedge(Actor *self);
void Koni_PounceOnTarget(Actor *self);
void Koni_MoveAroundNeighbor(Actor *self);
void Koni_StaggerAfterDamage(Actor *self);
void Koni_WanderNearHome(Actor *self);
void Koni_FleeFromTarget(Actor *self);
void Koni_DropInAndWander(Actor *self);
void Koni_HeldUntilLaunched(Actor *self);

/* 0x800FB360 in DAT/ST26T.BIN */
ActorFunc g_koniSteps[] = {
    Koni_HopInPlace,         Koni_RunLiftedPhase,     Koni_Explode,
    Koni_ChaseTarget,        Koni_FallOffLedge,       Koni_PounceOnTarget,
    Koni_MoveAroundNeighbor, Koni_StaggerAfterDamage, Koni_WanderNearHome,
    Koni_FleeFromTarget,     Koni_DropInAndWander,    Koni_HeldUntilLaunched,
};

void Koni_Init(Actor *self);
void Koni_RunStep(Actor *self);

/* 0x800FB354 in DAT/ST26T.BIN */
ActorFunc g_koniStates[] = {
    Koni_Init,
    Koni_RunStep,
    RemoveActorState,
};

/* 0x800FB3D8 in DAT/ST26T.BIN */
uint8_t g_koniWanderRanges[8] = {
    160, 160, 160, 160, 160, 160, 160, 160,
};
