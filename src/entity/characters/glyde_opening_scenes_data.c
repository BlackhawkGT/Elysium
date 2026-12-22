#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glyde_opening_scenes.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"

void Glyde_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Glyde_OpeningPart2_TalkOnCue11(Actor *self, EventScene *scene);

/* 0x800F110C */
SceneActorFunc g_glydeOpeningPart1Scenes[] = {
    Glyde_ApplySceneCues,
};

/* 0x800F5AD8 */
ActorSceneFunc g_glydeOpeningPart2Variants[] = {
    Glyde_OpeningPart2_TalkOnCue11,
};

void Glyde_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F38D8 */
ActorFunc g_glydeAfterForbiddenIslandStates[] = {
    Glyde_AfterForbiddenIsland_Init,
    Glyde_AfterForbiddenIsland_RunVariantSceneStep,
    RemoveActorState,
};

/* 0x800F62A8 */
SceneActorData *g_glydeMotionTrack = 0;

void Glyde_SceneAnimation5(Actor *self);
void Glyde_SceneAnimation0To1(Actor *self);
void Glyde_SceneAnimation2To3(Actor *self);
void Glyde_SceneWalkAnimation4(Actor *self);

/* 0x800F38E4 */
ActorFunc g_glydeAfterForbiddenIslandVariant0SceneSteps[] = {
    Glyde_SceneAnimation5,
};

/* 0x800F38E8 */
ActorFunc g_glydeAfterForbiddenIslandVariant1SceneSteps[] = {
    Glyde_SceneAnimation0To1, Glyde_SceneAnimation2To3, 0, 0, Glyde_SceneWalkAnimation4,
};

/* 0x800F38FC */
ActorFunc *g_glydeAfterForbiddenIslandSceneSteps[] = {
    g_glydeAfterForbiddenIslandVariant0SceneSteps,
    g_glydeAfterForbiddenIslandVariant1SceneSteps,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_glyde_opening_scenes_data[] = {
    {"DAT/ST1CT.BIN", &g_glydeMotionTrack, sizeof(g_glydeMotionTrack)},
    {0},
};
