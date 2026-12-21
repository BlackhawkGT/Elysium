#include "johnny_defense_platform_dispatch.h"
#include "state_tables.h"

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

void Geetz_MoveAlongWaypoints(Actor *self, EventScene *scene);
void Geetz_SulphurBottom_Variant1(Actor *self, struct EventScene *context);

/* 0x800F9504 */
ActorSceneFunc g_geetzSulphurBottomVariants[] = {
    Geetz_MoveAlongWaypoints,
    Geetz_SulphurBottom_Variant1,
};
