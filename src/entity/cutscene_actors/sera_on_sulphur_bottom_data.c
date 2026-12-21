#include "scene_actors.h"
#include "entity_helpers.h"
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_sera_on_sulphur_bottom_data[] = {
    {"DAT/ST1CT.BIN", &g_seraOnSulphurBottomMotionTrack, sizeof(g_seraOnSulphurBottomMotionTrack)},
    {0},
};
