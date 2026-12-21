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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_bluecher_5_data[] = {
    {"DAT/ST1CT.BIN", &g_bluecherMotion, sizeof(g_bluecherMotion)},
    {0},
};
