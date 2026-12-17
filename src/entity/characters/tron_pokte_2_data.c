#include "servbot_cutscene.h"
#include "state_tables.h"
#include "tron_story.h"
#include "game_functions.h"

void Tron_SulphurBottom_Variant0_PlayCueMotions(Actor *self, EventScene *scene);
void Tron_SulphurBottom_Variant1_PlayCueMotions(Actor *self, EventScene *scene);

/* 0x800F8F44 in DAT/ST4BT.BIN */
ActorSceneFunc g_tronSulphurBottomCueScripts[] = {
    Tron_SulphurBottom_Variant0_PlayCueMotions,
    Tron_SulphurBottom_Variant1_PlayCueMotions,
};

void Tron_Ending_PlayMotion1(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion2(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion3(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion4(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion5(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion6(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion7(Actor *self, EventScene *scene);

/* 0x800F1EBC */
ActorSceneFunc g_tronEndingSteps[] = {
    DoNothing,
    Tron_Ending_PlayMotion1,
    Tron_Ending_PlayMotion2,
    Tron_Ending_PlayMotion3,
    Tron_Ending_PlayMotion4,
    Tron_Ending_PlayMotion5,
    Tron_Ending_PlayMotion6,
    Tron_Ending_PlayMotion7,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_tron_pokte_2_data[] = {
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomCueScripts, sizeof(g_tronSulphurBottomCueScripts)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingSteps, sizeof(g_tronEndingSteps)},
    {0},
};
