#include "character_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void Johnny_DefensePlatform_Init(Actor *self);
void Johnny_DefensePlatform_RunStep(Actor *self);
void Johnny_DefensePlatform_CarriedOrThrown(Actor *self);

/* 0x80104C9C in DAT/ST15T.BIN */
ActorFunc g_johnnyDefensePlatformStates[] = {
    Johnny_DefensePlatform_Init,
    Johnny_DefensePlatform_RunStep,
    Johnny_DefensePlatform_CarriedOrThrown,
};

/* 0x80104C28 in DAT/ST15T.BIN */
CollisionCylinder g_johnnyDefensePlatformExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

void Johnny_DefensePlatform_WalkRoute(Actor *self);
void Johnny_DefensePlatform_RunToGoal(Actor *self);
void Johnny_DefensePlatform_TurnFromWall(Actor *self);
void Johnny_DefensePlatform_StandWhilePlayerNear(Actor *self);
void Johnny_DefensePlatform_SprayAtRoutePoint(Actor *self);
void Johnny_DefensePlatform_JumpOntoLinkedModel(Actor *self);
void Johnny_DefensePlatform_CarryModelAway(Actor *self);
void Johnny_DefensePlatform_FallToGround(Actor *self);
void Johnny_DefensePlatform_KnockedDown(Actor *self);
void Johnny_DefensePlatform_LandAfterThrow(Actor *self);
void Johnny_DefensePlatform_GetUp(Actor *self);
void Johnny_DefensePlatform_RunAroundSmoking(Actor *self);

/* 0x80104CA8 in DAT/ST15T.BIN */
ActorFunc g_johnnyDefensePlatformSteps[] = {
    Johnny_DefensePlatform_WalkRoute,
    Johnny_DefensePlatform_RunToGoal,
    Johnny_DefensePlatform_TurnFromWall,
    Johnny_DefensePlatform_StandWhilePlayerNear,
    Johnny_DefensePlatform_SprayAtRoutePoint,
    Johnny_DefensePlatform_JumpOntoLinkedModel,
    Johnny_DefensePlatform_CarryModelAway,
    Johnny_DefensePlatform_FallToGround,
    Johnny_DefensePlatform_KnockedDown,
    Johnny_DefensePlatform_LandAfterThrow,
    Johnny_DefensePlatform_GetUp,
    Johnny_DefensePlatform_RunAroundSmoking,
};
