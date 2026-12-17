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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_shu_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_shuScriptedSteps, sizeof(g_shuScriptedSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_shuScriptedSteps, sizeof(g_shuScriptedSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_shuScriptedSteps, sizeof(g_shuScriptedSteps)},
    {"DAT/ST3001T.BIN", (void *)&g_shuScriptedSteps, sizeof(g_shuScriptedSteps)},
    {"DAT/ST30T.BIN", (void *)&g_shuScriptedSteps, sizeof(g_shuScriptedSteps)},
    {"DAT/ST31T.BIN", (void *)&g_shuScriptedSteps, sizeof(g_shuScriptedSteps)},
    {0},
};
