#include "appo_and_dah_front_steps.h"
#include "appo_and_dah_scene_updates.h"
#include "game_globals.h"
#include "state_tables.h"
#include "appo_and_dah_carried.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_appo_and_dah_front_of_base_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahEvent1DCollisionShape, sizeof(g_appoAndDahEvent1DCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahFrontOfBaseAtBaseSteps, sizeof(g_appoAndDahFrontOfBaseAtBaseSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahFrontOfBaseDownedSteps, sizeof(g_appoAndDahFrontOfBaseDownedSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahFrontOfBaseEscortSteps, sizeof(g_appoAndDahFrontOfBaseEscortSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahFrontOfBaseExtraCollisionShapes, sizeof(g_appoAndDahFrontOfBaseExtraCollisionShapes)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahFrontOfBaseLiftedSteps, sizeof(g_appoAndDahFrontOfBaseLiftedSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahFrontOfBaseStates, sizeof(g_appoAndDahFrontOfBaseStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahSecondTwinScenes, sizeof(g_appoAndDahSecondTwinScenes)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahVariant2Scenes, sizeof(g_appoAndDahVariant2Scenes)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahVariant3Scenes, sizeof(g_appoAndDahVariant3Scenes)},
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahVariant4Scenes, sizeof(g_appoAndDahVariant4Scenes)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahEvent1DCollisionShape, sizeof(g_appoAndDahEvent1DCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahFrontOfBaseAtBaseSteps, sizeof(g_appoAndDahFrontOfBaseAtBaseSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahFrontOfBaseDownedSteps, sizeof(g_appoAndDahFrontOfBaseDownedSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahFrontOfBaseEscortSteps, sizeof(g_appoAndDahFrontOfBaseEscortSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahFrontOfBaseExtraCollisionShapes, sizeof(g_appoAndDahFrontOfBaseExtraCollisionShapes)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahFrontOfBaseLiftedSteps, sizeof(g_appoAndDahFrontOfBaseLiftedSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahFrontOfBaseStates, sizeof(g_appoAndDahFrontOfBaseStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahSecondTwinScenes, sizeof(g_appoAndDahSecondTwinScenes)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahVariant2Scenes, sizeof(g_appoAndDahVariant2Scenes)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahVariant3Scenes, sizeof(g_appoAndDahVariant3Scenes)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahVariant4Scenes, sizeof(g_appoAndDahVariant4Scenes)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahEvent1DCollisionShape, sizeof(g_appoAndDahEvent1DCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahFrontOfBaseAtBaseSteps, sizeof(g_appoAndDahFrontOfBaseAtBaseSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahFrontOfBaseDownedSteps, sizeof(g_appoAndDahFrontOfBaseDownedSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahFrontOfBaseEscortSteps, sizeof(g_appoAndDahFrontOfBaseEscortSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahFrontOfBaseExtraCollisionShapes, sizeof(g_appoAndDahFrontOfBaseExtraCollisionShapes)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahFrontOfBaseLiftedSteps, sizeof(g_appoAndDahFrontOfBaseLiftedSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahFrontOfBaseStates, sizeof(g_appoAndDahFrontOfBaseStates)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahSecondTwinScenes, sizeof(g_appoAndDahSecondTwinScenes)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahVariant2Scenes, sizeof(g_appoAndDahVariant2Scenes)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahVariant3Scenes, sizeof(g_appoAndDahVariant3Scenes)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahVariant4Scenes, sizeof(g_appoAndDahVariant4Scenes)},
    {"DAT/ST21T.BIN", (void *)&g_appoAndDahCalbaniaAtEndSteps, sizeof(g_appoAndDahCalbaniaAtEndSteps)},
    {"DAT/ST21T.BIN", (void *)&g_appoAndDahCalbaniaExtraCollisionShapes, sizeof(g_appoAndDahCalbaniaExtraCollisionShapes)},
    {"DAT/ST21T.BIN", (void *)&g_appoAndDahCalbaniaPlainsLiftedSteps, sizeof(g_appoAndDahCalbaniaPlainsLiftedSteps)},
    {"DAT/ST21T.BIN", (void *)&g_appoAndDahCalbaniaStates, sizeof(g_appoAndDahCalbaniaStates)},
    {"DAT/ST22T.BIN", (void *)&g_appoAndDahCalbaniaAtEndSteps, sizeof(g_appoAndDahCalbaniaAtEndSteps)},
    {"DAT/ST22T.BIN", (void *)&g_appoAndDahCalbaniaExtraCollisionShapes, sizeof(g_appoAndDahCalbaniaExtraCollisionShapes)},
    {"DAT/ST22T.BIN", (void *)&g_appoAndDahCalbaniaPlainsLiftedSteps, sizeof(g_appoAndDahCalbaniaPlainsLiftedSteps)},
    {"DAT/ST22T.BIN", (void *)&g_appoAndDahCalbaniaStates, sizeof(g_appoAndDahCalbaniaStates)},
    {0},
};
