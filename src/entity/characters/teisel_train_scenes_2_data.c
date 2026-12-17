#include "state_tables.h"
#include "teisel_sulphur_bottom.h"

void Teisel_Ending_StartAnimationWhenSignaled(Actor *self);
void Teisel_Ending_TalkFromFrame40(Actor *self);
void Teisel_Ending_TalkUntilAnimationEnds(Actor *self);
void Teisel_SulphurBottom_ApplyCues(Actor *self, EventScene *scene);
void Teisel_ApplyMotionCues(Actor *self, EventScene *scene);

/* 0x800F2130 */
ActorFunc g_teiselEndingSteps[] = {
    Teisel_Ending_StartAnimationWhenSignaled,
    Teisel_Ending_TalkFromFrame40,
    Teisel_Ending_TalkUntilAnimationEnds,
};

/* 0x800F96D8 */
ActorSceneFunc g_teiselSulphurBottomVariants[] = {
    Teisel_SulphurBottom_ApplyCues,
    Teisel_ApplyMotionCues,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_teisel_train_scenes_2_data[] = {
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomVariants, sizeof(g_teiselSulphurBottomVariants)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingSteps, sizeof(g_teiselEndingSteps)},
    {0},
};
