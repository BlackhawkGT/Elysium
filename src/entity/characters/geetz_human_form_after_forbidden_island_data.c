#include "collision_shape.h"
#include "entity.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_scene.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"

void GeetzHumanForm_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F4404 */
ActorFunc g_geetzHumanFormAfterForbiddenIslandStates[] = {
    GeetzHumanForm_AfterForbiddenIsland_Init,
    GeetzHumanForm_AfterForbiddenIsland_RunSceneStepAndAnimate,
    RemoveActorState,
};

extern ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant0SceneSteps[];
extern ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant1SceneSteps[];
extern ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant2SceneSteps[];

/* 0x800F443C */
ActorFunc *g_geetzHumanFormAfterForbiddenIslandSceneSteps[] = {
    g_geetzHumanFormAfterForbiddenIslandVariant0SceneSteps,
    g_geetzHumanFormAfterForbiddenIslandVariant1SceneSteps,
    g_geetzHumanFormAfterForbiddenIslandVariant2SceneSteps,
};

/* 0x800F2004 */
CollisionShape g_geetzHumanFormAfterGeetzBattleCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62C8 */
SceneActorData *g_geetzHumanFormMotionTrack = 0;

void UpdateGeetzHumanForm_AfterGeetzBattle_StandStill(Actor *self);

/* 0x800F2000 */
Handler g_geetzHumanFormAfterGeetzBattleScripts[] = {
    UpdateGeetzHumanForm_AfterGeetzBattle_StandStill,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_geetz_human_form_after_forbidden_island_data[] = {
    {"DAT/ST1CT.BIN", &g_geetzHumanFormMotionTrack, sizeof(g_geetzHumanFormMotionTrack)},
    {0},
};
