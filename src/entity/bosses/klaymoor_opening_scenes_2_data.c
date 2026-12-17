#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"

void Klaymoor_AfterForbiddenIsland_Variant1_TalkThenHideOnCue0(Actor *self);
void Klaymoor_AfterForbiddenIsland_Variant1_TalkOnCue1(Actor *self);
void Klaymoor_AfterForbiddenIsland_Variant1_WalkForwardOnCue4(Actor *self);

/* 0x800F41F0 */
ActorFunc g_klaymoorAfterForbiddenIslandVariant1SceneSteps[] = {
    Klaymoor_AfterForbiddenIsland_Variant1_TalkThenHideOnCue0, Klaymoor_AfterForbiddenIsland_Variant1_TalkOnCue1, 0, 0,
    Klaymoor_AfterForbiddenIsland_Variant1_WalkForwardOnCue4,
};

extern ActorFunc g_klaymoorAfterForbiddenIslandVariant0SceneSteps[];
extern ActorFunc g_klaymoorAfterForbiddenIslandVariant1SceneSteps[];

/* 0x800F4204 */
ActorFunc *g_klaymoorAfterForbiddenIslandSceneSteps[] = {
    g_klaymoorAfterForbiddenIslandVariant0SceneSteps,
    g_klaymoorAfterForbiddenIslandVariant1SceneSteps,
};
