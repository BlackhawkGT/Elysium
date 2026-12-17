#include "game_functions.h"
#include "state_tables.h"

void Roll_Ending_StartAnimation1(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation2WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation3WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation4WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation5WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation6WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation7WithFace(Actor *self, EventScene *scene);
void Roll_SulphurBottom_WalkOnCues(Actor *self, EventScene *scene);
void Roll_SulphurBottom_TalkFromCueTime20(Actor *self, EventScene *scene);

/* 0x800F1CE0 */
ActorSceneFunc g_rollEndingSteps[] = {
    DoNothing,
    Roll_Ending_StartAnimation1,
    Roll_Ending_PlayAnimation2WithFace,
    Roll_Ending_PlayAnimation3WithFace,
    Roll_Ending_PlayAnimation4WithFace,
    Roll_Ending_PlayAnimation5WithFace,
    Roll_Ending_PlayAnimation6WithFace,
    Roll_Ending_PlayAnimation7WithFace,
};

/* 0x800F8E04 */
ActorSceneFunc g_rollSulphurBottomVariants[] = {
    Roll_SulphurBottom_WalkOnCues,
    DoNothing,
    Roll_SulphurBottom_TalkFromCueTime20,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_2_data[] = {
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomVariants, sizeof(g_rollSulphurBottomVariants)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingSteps, sizeof(g_rollEndingSteps)},
    {0},
};
