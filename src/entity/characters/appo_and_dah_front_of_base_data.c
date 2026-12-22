#include "appo_and_dah.h"
#include "appo_and_dah_carried.h"
#include "appo_and_dah_front_steps.h"
#include "appo_and_dah_scene_updates.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "state_tables.h"

void AppoAndDah_CalbaniaPlains_Init(Actor *self);
void AppoAndDah_CalbaniaPlains_RunLeadStep(Actor *self);
void AppoAndDah_CalbaniaPlains_RunAtEndStep(Actor *self);
void AppoAndDah_FrontOfBase_Init(Actor *self);
void AppoAndDah_FrontOfBase_RunEscortStep(Actor *self);
void AppoAndDah_FrontOfBase_RunDownedStep(Actor *self);
void AppoAndDah_FrontOfBase_RunAtBaseStep(Actor *self);
void AppoAndDah_FrontOfBase_StopAndStartRoute(Actor *self);
void AppoAndDah_FrontOfBase_RunToNextRoutePoint(Actor *self);
void AppoAndDah_FrontOfBase_WalkToNextRoutePoint(Actor *self);
void AppoAndDah_FrontOfBase_RunBackAlongRoute(Actor *self);
void AppoAndDah_FrontOfBase_StandStill(Actor *self);
void AppoAndDah_FrontOfBase_ShootNearestEnemy(Actor *self);
void AppoAndDah_FrontOfBase_SteerAwayFromNearestActor(Actor *self);
void AppoAndDah_FrontOfBase_PauseOnRoute(Actor *self);
void AppoAndDah_FrontOfBase_FallToGround(Actor *self);
void AppoAndDah_FrontOfBase_KnockedDown(Actor *self);
void AppoAndDah_FrontOfBase_SlideFromHit(Actor *self);
void AppoAndDah_FrontOfBase_BounceOffWall(Actor *self);
void AppoAndDah_FrontOfBase_StayDown(Actor *self);
void AppoAndDah_FrontOfBase_FallWhileDown(Actor *self);
void AppoAndDah_FrontOfBase_KnockDown(Actor *self);
void AppoAndDah_FrontOfBase_StopAtBase(Actor *self);
void AppoAndDah_FrontOfBase_WaitAtRouteEnd(Actor *self);
void AppoAndDah_FrontOfBase_WalkToWaitingSpot(Actor *self);
void AppoAndDah_FrontOfBase_FallAtBase(Actor *self);
void AppoAndDah_FrontOfBase_FlinchAtBase(Actor *self);
void AppoAndDah_FrontOfBase_RunPartsAnimation10(Actor *self, EventScene *scene);
void AppoAndDah_FrontOfBase_RunLiftedStep(Actor *self);
void AppoAndDah_CalbaniaPlains_RunLiftedStep(Actor *self);

/* 0x800F5694 in DAT/ST21T.BIN */
ActorFunc g_appoAndDahCalbaniaStates[] = {
    AppoAndDah_CalbaniaPlains_Init,
    AppoAndDah_CalbaniaPlains_RunLeadStep,
    AppoAndDah_CalbaniaPlains_RunAtEndStep,
    AppoAndDah_CalbaniaPlains_RunLiftedStep,
};

/* 0x801035BC in DAT/ST1F01T.BIN */
ActorFunc g_appoAndDahFrontOfBaseStates[] = {
    AppoAndDah_FrontOfBase_Init,          AppoAndDah_FrontOfBase_RunEscortStep, AppoAndDah_FrontOfBase_RunDownedStep,
    AppoAndDah_FrontOfBase_RunAtBaseStep, AppoAndDah_FrontOfBase_RunLiftedStep,
};

/* 0x801035D0 in DAT/ST1F01T.BIN */
ActorFunc g_appoAndDahFrontOfBaseEscortSteps[] = {
    AppoAndDah_FrontOfBase_StopAndStartRoute,
    AppoAndDah_FrontOfBase_RunToNextRoutePoint,
    AppoAndDah_FrontOfBase_WalkToNextRoutePoint,
    AppoAndDah_FrontOfBase_RunBackAlongRoute,
    AppoAndDah_FrontOfBase_StandStill,
    AppoAndDah_FrontOfBase_ShootNearestEnemy,
    AppoAndDah_FrontOfBase_SteerAwayFromNearestActor,
    AppoAndDah_FrontOfBase_PauseOnRoute,
    AppoAndDah_FrontOfBase_FallToGround,
    AppoAndDah_FrontOfBase_KnockedDown,
    AppoAndDah_FrontOfBase_SlideFromHit,
    AppoAndDah_FrontOfBase_BounceOffWall,
};

/* 0x80103600 in DAT/ST1F01T.BIN */
ActorFunc g_appoAndDahFrontOfBaseDownedSteps[] = {
    AppoAndDah_FrontOfBase_StayDown,
    AppoAndDah_FrontOfBase_FallWhileDown,
    AppoAndDah_FrontOfBase_KnockDown,
};

/* 0x8010360C in DAT/ST1F01T.BIN */
ActorFunc g_appoAndDahFrontOfBaseAtBaseSteps[] = {
    AppoAndDah_FrontOfBase_StopAtBase, AppoAndDah_FrontOfBase_WaitAtRouteEnd, AppoAndDah_FrontOfBase_WalkToWaitingSpot,
    AppoAndDah_FrontOfBase_FallAtBase, AppoAndDah_FrontOfBase_FlinchAtBase,
};

/* 0x80103630 in DAT/ST1F01T.BIN */
ActorSceneFunc g_appoAndDahSecondTwinScenes[] = {
    AppoAndDah_FrontOfBase_RunPartsAnimation10,
};

void AppoAndDah_CalbaniaPlains_StopAtEnd(Actor *self);
void AppoAndDah_CalbaniaPlains_StandAtEndSpot(Actor *self);
void AppoAndDah_CalbaniaPlains_WalkToEndSpot(Actor *self);
void AppoAndDah_CalbaniaPlains_FlinchAtEnd(Actor *self);

/* 0x800F56C4 in DAT/ST21T.BIN */
ActorFunc g_appoAndDahCalbaniaAtEndSteps[] = {
    AppoAndDah_CalbaniaPlains_StopAtEnd,
    AppoAndDah_CalbaniaPlains_StandAtEndSpot,
    AppoAndDah_CalbaniaPlains_WalkToEndSpot,
    AppoAndDah_CalbaniaPlains_FlinchAtEnd,
};

void AppoAndDah_Carried(Actor *self);
void AppoAndDah_FrontOfBase_Carried(Actor *self);
void AppoAndDah_FrontOfBase_LandAfterThrow(Actor *self);
void AppoAndDah_FrontOfBase_TumbleAfterThrow(Actor *self);
void AppoAndDah_FrontOfBase_Variant2_CyclePartsOnFlag(Actor *self, EventScene *scene);
void AppoAndDah_FrontOfBase_Variant3_CyclePartsOnFlag(Actor *self, EventScene *scene);
void AppoAndDah_FrontOfBase_Variant4_CyclePartsOnFlag(Actor *self, EventScene *scene);

/* 0x800F56D4 in DAT/ST21T.BIN */
ActorFunc g_appoAndDahCalbaniaPlainsLiftedSteps[] = {
    AppoAndDah_Carried,
    AppoAndDah_FallAfterThrow,
};

/* 0x80103620 in DAT/ST1F01T.BIN */
ActorFunc g_appoAndDahFrontOfBaseLiftedSteps[] = {
    AppoAndDah_FrontOfBase_Carried,
    AppoAndDah_FrontOfBase_LandAfterThrow,
    AppoAndDah_FrontOfBase_TumbleAfterThrow,
};

/* 0x80103640 in DAT/ST1F01T.BIN */
ActorSceneFunc g_appoAndDahVariant2Scenes[] = {
    AppoAndDah_FrontOfBase_Variant2_CyclePartsOnFlag,
};

/* 0x80103650 in DAT/ST1F01T.BIN */
ActorSceneFunc g_appoAndDahVariant3Scenes[] = {
    AppoAndDah_FrontOfBase_Variant3_CyclePartsOnFlag,
};

/* 0x80103660 in DAT/ST1F01T.BIN */
ActorSceneFunc g_appoAndDahVariant4Scenes[] = {
    AppoAndDah_FrontOfBase_Variant4_CyclePartsOnFlag,
};

/* 0x801034EC */
CollisionCylinder g_appoAndDahFrontOfBaseExtraCollisionShapes = {
    0, 0, 0, 64, -64, 64,
};

/* 0x80103634 */
CollisionShape g_appoAndDahEvent1DCollisionShape = {
    -32, 32, -192, 0, -32, 32,
};

/* 0x800F55B0 in DAT/ST21T.BIN */
CollisionCylinder g_appoAndDahCalbaniaExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x801034F8 */
AppoAndDahEscortRoutePoint g_appoAndDahEscortRoute[14] = {
    { { -4408, -4264 }, { -1824, -1704 }, 3, { 1, 4, 3, 2, 0 } },
    { { -3080, -3000 }, { -184, -378 }, 3, { 2, 4, 5, 3, 0 } },
    { { -2201, -1679 }, { -2260, -1229 }, 3, { 3, 6, 8, 4, 0 } },
    { { -2086, -3056 }, { -3981, -3984 }, 3, { 6, 5, 7, 2, 0 } },
    { { -1051, -1017 }, { 885, 715 }, 1, { 5, 6, 0, 0, 0 } },
    { { -723, -1015 }, { 1420, 543 }, 1, { 7, 9, 0, 0, 0 } },
    { { -2144, -458 }, { -2183, -4979 }, 1, { 7, 8, 0, 0, 0 } },
    { { 468, -498 }, { -1084, -1766 }, 0, { 9, 0, 0, 0, 0 } },
    { { 1181, 2883 }, { -3351, -3837 }, 0, { 7, 0, 0, 0, 0 } },
    { { 1414, 1645 }, { 627, -495 }, 0, { 10, 0, 0, 0, 0 } },
    { { 2048, 3768 }, { 1904, 608 }, 0, { 11, 0, 0, 0, 0 } },
    { { 5120, 5120 }, { -116, -116 }, 0, { 0, 0, 0, 0, 0 } },
    /* These two spots are not on the route. They are where the two wait at the goal and where they end up. */
    { { 5520, 5232 }, { -116, -116 }, 0, { 0, 0, 0, 0, 0 } },
    { { 5400, 5319 }, { -48, -48 }, 0, { 0, 0, 0, 0, 0 } },
};
