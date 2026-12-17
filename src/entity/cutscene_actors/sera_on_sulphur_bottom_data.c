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
