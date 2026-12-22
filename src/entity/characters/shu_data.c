#include "collision_shape.h"
#include "game_globals.h"
#include "state_tables.h"

void Shu_Carried(Actor *self);
void Shu_FallAfterHit(Actor *self);
void Shu_GetUpAfterLanding(Actor *self);

/* 0x80103868 in DAT/ST1F01T.BIN */
ActorFunc g_shuCarrySteps[] = {
    Shu_Carried,
    Shu_FallAfterHit,
    Shu_GetUpAfterLanding,
};

/* 0x80103670 in DAT/ST1F01T.BIN */
CollisionShape g_shuCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x8010367C in DAT/ST1F01T.BIN */
CollisionCylinder g_shuExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

void Shu_TalkThenTurnOnCues(Actor *self);
void Shu_StepForwardOnCues(Actor *self);
void Shu_TalkThenWalkAwayOnCues(Actor *self);
void Shu_WalkInUntilCue(Actor *self);
void Shu_HoldPropAndReactToPlayer(Actor *self);
void Shu_WalkToSpotAndTalkOnCues(Actor *self);
void Shu_WalkForwardOnFloor(Actor *self);

/* 0x80103824 in DAT/ST1F01T.BIN */
ActorFunc g_shuScriptedSteps[] = {
    Shu_TalkThenTurnOnCues,       Shu_StepForwardOnCues,       Shu_TalkThenWalkAwayOnCues, Shu_WalkInUntilCue,
    Shu_HoldPropAndReactToPlayer, Shu_WalkToSpotAndTalkOnCues, Shu_WalkForwardOnFloor,
};
