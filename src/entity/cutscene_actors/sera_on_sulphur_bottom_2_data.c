#include "gatz_human_form.h"
#include "state_tables.h"

void Klaymoor_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self);
void GatzHumanForm_Variant0_TalkOnCue1(Actor *self);
void SeraOnSulphurBottom_Variant0_TalkOnCue1(Actor *self);
void SeraOnSulphurBottom_Variant0_TalkOnCue2(Actor *self);
void SeraOnSulphurBottom_Variant0_TalkOnCue3(Actor *self);
void SeraOnSulphurBottom_Variant0_TalkOnCue4(Actor *self);
void SeraOnSulphurBottom_Variant0_TalkOnCue5(Actor *self);

/* 0x800F41EC */
ActorFunc g_klaymoorAfterForbiddenIslandVariant0SceneSteps[] = {
    Klaymoor_AfterForbiddenIsland_Variant0_TalkOnCue0,
};

/* 0x800F42AC */
ActorFunc g_gatzHumanFormVariant0SceneSteps[] = {
    GatzHumanForm_Variant0_TalkOnCue0,
    GatzHumanForm_Variant0_TalkOnCue1,
    GatzHumanForm_Variant0_LeapAwayOnCue2,
};

/* 0x800F47FC */
ActorFunc g_seraOnSulphurBottomVariant0SceneSteps[] = {
    0,
    SeraOnSulphurBottom_Variant0_TalkOnCue1,
    SeraOnSulphurBottom_Variant0_TalkOnCue2,
    SeraOnSulphurBottom_Variant0_TalkOnCue3,
    SeraOnSulphurBottom_Variant0_TalkOnCue4,
    SeraOnSulphurBottom_Variant0_TalkOnCue5,
};

/* 0x800F4814 */
ActorFunc *g_seraOnSulphurBottomSceneSteps[1] = {
    g_seraOnSulphurBottomVariant0SceneSteps,
};
