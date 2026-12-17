#include "character_functions.h"
#include "state_tables.h"

void Teisel_SceneAnimation17(Actor *self);
void Teisel_SceneAnimation18(Actor *self);
void Teisel_SceneAnimation1To3(Actor *self);
void Teisel_SceneAnimationFrom4(Actor *self);
void Teisel_SceneAnimation7To8(Actor *self);
void Teisel_SceneAnimation13To14(Actor *self);
void Teisel_SceneAnimation15To16(Actor *self);

/* 0x800F3A48 */
ActorFunc g_teiselAfterForbiddenIslandVariant0SceneSteps[] = {
    Teisel_SceneAnimation17,
    Teisel_SceneAnimation18,
};

/* 0x800F3A50 */
ActorFunc g_teiselAfterForbiddenIslandVariant1SceneSteps[] = {
    Teisel_SceneAnimation1To3,
};

/* 0x800F3A54 */
ActorFunc g_teiselAfterForbiddenIslandVariant2SceneSteps[] = {
    Teisel_SceneAnimationFrom4,  Teisel_SceneAnimation7To8,   Teisel_SceneAnimation9To11,
    Teisel_SceneAnimation13To14, Teisel_SceneAnimation15To16,
};

/* 0x800F3A68 */
ActorFunc *g_teiselAfterForbiddenIslandSceneSteps[3] = {
    g_teiselAfterForbiddenIslandVariant0SceneSteps,
    g_teiselAfterForbiddenIslandVariant1SceneSteps,
    g_teiselAfterForbiddenIslandVariant2SceneSteps,
};
