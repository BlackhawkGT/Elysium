#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"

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

extern ActorFunc g_glydeAfterForbiddenIslandVariant0SceneSteps[];
extern ActorFunc g_glydeAfterForbiddenIslandVariant1SceneSteps[];

/* 0x800F38FC */
ActorFunc *g_glydeAfterForbiddenIslandSceneSteps[] = {
    g_glydeAfterForbiddenIslandVariant0SceneSteps,
    g_glydeAfterForbiddenIslandVariant1SceneSteps,
};
