#include "character_functions.h"
#include "state_tables.h"

void Tron_SceneAnimation11(Actor *self);
void Tron_SceneAnimation12To13(Actor *self);
void Tron_SceneRandomIdle(Actor *self);
void Tron_SceneAnimationFrom4(Actor *self);
void Tron_SceneAnimation5To7(Actor *self);
void Tron_SceneAnimation9To10(Actor *self);

/* 0x800F3D7C */
ActorFunc g_tronAfterForbiddenIslandVariant0SceneSteps[] = {
    Tron_SceneAnimation11,
    Tron_SceneAnimation12To13,
};

/* 0x800F3D84 */
ActorFunc g_tronAfterForbiddenIslandVariant1SceneSteps[] = {
    Tron_SceneRandomIdle,
};

/* 0x800F3D88 */
ActorFunc g_tronAfterForbiddenIslandVariant2SceneSteps[] = {
    Tron_SceneAnimationFrom4, 0, Tron_SceneAnimation5To7, 0, Tron_SceneAnimation9To10,
};

/* 0x800F3D9C */
ActorFunc *g_tronAfterForbiddenIslandSceneSteps[3] = {
    g_tronAfterForbiddenIslandVariant0SceneSteps,
    g_tronAfterForbiddenIslandVariant1SceneSteps,
    g_tronAfterForbiddenIslandVariant2SceneSteps,
};
