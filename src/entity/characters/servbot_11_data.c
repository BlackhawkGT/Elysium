#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "servbot_cutscene.h"
#include "servbot_ending.h"

void Servbot_WalkRoute(Actor *self);
void Servbot_RunIdleBehavior(Actor *self);
void Servbot_TalkToPlayer(Actor *self);
void Servbot_WatchPlayer(Actor *self);
void Servbot_CollapseOnBack(Actor *self);
void Servbot_FallBackward(Actor *self);
void Servbot_GetUpFromBack(Actor *self);
void Servbot_FallForward(Actor *self);
void Servbot_GetUpFromFront(Actor *self);
void Servbot_FallOffLedge(Actor *self);
void Servbot_FallAfterBump(Actor *self);

/* 0x800F44CC in DAT/ST24T.BIN */
ActorFunc g_servbotSteps[] = {
    Servbot_WalkRoute,   Servbot_RunIdleBehavior, Servbot_TalkToPlayer, Servbot_WatchPlayer,
    DoNothing,           Servbot_CollapseOnBack,  Servbot_FallBackward, Servbot_GetUpFromBack,
    Servbot_FallForward, Servbot_GetUpFromFront,  Servbot_FallOffLedge, Servbot_FallAfterBump,
};

void Servbot_Cutscene_Variant0Script(Actor *self, EventScene *scene);

/* 0x800F1F40 */
ActorSceneFunc g_servbotEndingSteps[] = {
    Servbot_Ending_PaceBackAndForth,
    Servbot_Ending_StandThenWalk,
    Servbot_Ending_TalkThenWalk,
};

/* 0x801067B0 */
ActorSceneFunc g_servbotCutsceneScripts[] = {
    Servbot_Cutscene_Variant0Script,
    Servbot_Cutscene_Variant1Script,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_11_data[] = {
    {"DAT/ST24T.BIN", (void *)&g_servbotSteps, sizeof(g_servbotSteps)},
    {"DAT/ST28T.BIN", (void *)&g_servbotCutsceneScripts, sizeof(g_servbotCutsceneScripts)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotSteps, sizeof(g_servbotSteps)},
    {"DAT/ST54T.BIN", (void *)&g_servbotEndingSteps, sizeof(g_servbotEndingSteps)},
    {0},
};
