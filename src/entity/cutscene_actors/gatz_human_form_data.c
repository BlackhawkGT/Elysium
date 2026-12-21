#include "scene_actors.h"
#include "entity_helpers.h"
#include "gatz_human_form.h"
#include "sera_on_sulphur_bottom_scene.h"
#include "state_tables.h"
#include "scalar_types.h"

/* 0x800F42A0 */
ActorFunc g_gatzHumanFormStates[] = {
    GatzHumanForm_Init,
    GatzHumanForm_RunSceneStepAndAnimate,
    RemoveActorState,
};

extern ActorFunc g_gatzHumanFormVariant0SceneSteps[];

/* 0x800F42B8 */
ActorFunc *g_gatzHumanFormSceneSteps[1] = {
    g_gatzHumanFormVariant0SceneSteps,
};

/* 0x800F62C4 */
SceneActorData *g_gatzHumanFormMotionTrack = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_gatz_human_form_data[] = {
    {"DAT/ST1CT.BIN", &g_gatzHumanFormMotionTrack, sizeof(g_gatzHumanFormMotionTrack)},
    {0},
};
