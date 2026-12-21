#include "game_globals.h"
#include "state_tables.h"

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
