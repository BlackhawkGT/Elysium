#include "entity_helpers.h"
#include "face_animation.h"
#include "gatz_human_form.h"
#include "scene_actors.h"
#include "sera_on_sulphur_bottom_scene.h"
#include "state_tables.h"

void SeraOnSulphurBottom_Init(Actor *self);

/* 0x800F47F0 */
ActorFunc g_seraOnSulphurBottomStates[] = {
    SeraOnSulphurBottom_Init,
    SeraOnSulphurBottom_RunVariantSceneStep,
    RemoveActorState,
};

/* 0x800F62D4 */
SceneActorData *g_seraOnSulphurBottomMotionTrack = 0;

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

/* 0x800F4848 */
FaceCue g_seraOnSulphurBottomVariant0EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F4850 */
FaceCue g_seraOnSulphurBottomVariant0MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_sera_on_sulphur_bottom_data[] = {
    {"DAT/ST1CT.BIN", &g_seraOnSulphurBottomMotionTrack, sizeof(g_seraOnSulphurBottomMotionTrack)},
    {0},
};
