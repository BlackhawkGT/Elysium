#include "scene_actors.h"
#include "entity_helpers.h"
#include "geetz_scene.h"
#include "state_tables.h"
#include "scalar_types.h"

void Bluecher_InitSceneActor(Actor *self);

/* 0x800F33A0 */
ActorFunc g_bluecherAfterForbiddenIslandStates[] = {
    Bluecher_InitSceneActor,
    Bluecher_RunSceneStepAndAnimate,
    RemoveActorState,
};

/* 0x800F629C */
SceneActorData *g_bluecherMotion = 0;
