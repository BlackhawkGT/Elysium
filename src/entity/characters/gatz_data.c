#include "scene_actors.h"
#include "collision_shape.h"
#include "entity.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gatz_scene_states.h"
#include "state_tables.h"
#include "scalar_types.h"

void Gatz_GrampsShipScene_FlyInOnCue5(Actor *self, EventScene *scene);
void Gatz_GrampsShipScene_ShrinkAwayThenFire(Actor *self, EventScene *scene);
void Gatz_GrampsShipScene_FlyByOnCues(Actor *self, EventScene *scene);
void Gatz_GrampsShipScene_HoldPose(Actor *self, struct EventScene *scene);
void Gatz_GrampsShipScene_DriftAndReturnOnCues(Actor *self, EventScene *scene);

/* 0x800F56A4 */
ActorSceneFunc g_gatzGrampsShipSceneVariants[] = {
    Gatz_GrampsShipScene_FlyInOnCue5, Gatz_GrampsShipScene_ShrinkAwayThenFire,   Gatz_GrampsShipScene_FlyByOnCues,
    Gatz_GrampsShipScene_HoldPose,    Gatz_GrampsShipScene_DriftAndReturnOnCues,
};

void Gatz_OpeningPart2_RiseToHeight(Actor *self, struct EventScene *scene);
void Gatz_OpeningPart2_TakeOffAndBankAway(Actor *self, EventScene *scene);
void Gatz_OpeningPart2_ReappearAndFlyOff(Actor *self, EventScene *scene);

/* 0x800F5F24 */
ActorSceneFunc g_gatzOpeningPart2Variants[] = {
    Gatz_OpeningPart2_RiseToHeight,
    Gatz_OpeningPart2_TakeOffAndBankAway,
    Gatz_OpeningPart2_ReappearAndFlyOff,
};

void Gatz_AfterForbiddenIsland_InitAndRunVariantState(Actor *self);

/* 0x800F4258 */
ActorFunc g_gatzAfterForbiddenIslandStates[] = {
    Gatz_AfterForbiddenIsland_InitAndRunVariantState,
    Gatz_AfterForbiddenIsland_RunVariantStateAndAnimate,
    RemoveActorState,
};

extern ActorFunc g_gatzAfterForbiddenIslandVariant0SceneSteps[];

/* 0x800F4274 */
ActorFunc *g_gatzAfterForbiddenIslandSceneSteps[] = {
    g_gatzAfterForbiddenIslandVariant0SceneSteps,
};

/* 0x800F4278 */
FaceStep g_gatzUnusedEyeSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F427C */
FaceAnimation g_gatzUnusedEyes[1] = {
    g_gatzUnusedEyeSteps,
};

/* 0x800F4280 */
FaceStep g_gatzUnusedMouthSteps0[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F4284 */
FaceStep g_gatzUnusedMouthSteps1[2] = {
    /* 0 */ FACE_SHOW(0, 3),
    /* 1 */ FACE_SHOW_LOOP(1, 3),
};

/* 0x800F428C */
FaceAnimation g_gatzUnusedMouth[2] = {
    g_gatzUnusedMouthSteps0,
    g_gatzUnusedMouthSteps1,
};

/* 0x800F4294 */
FaceCue g_gatzUnusedFaceCues[3] = {
    /* 0 */ { 1, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F62C0 */
SceneActorData *g_gatzAfterForbiddenIslandData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_gatz_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_gatzOpeningPart2Variants, sizeof(g_gatzOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzAfterForbiddenIslandData, sizeof(g_gatzAfterForbiddenIslandData)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzAfterForbiddenIslandSceneSteps, sizeof(g_gatzAfterForbiddenIslandSceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzAfterForbiddenIslandStates, sizeof(g_gatzAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzUnusedEyeSteps, sizeof(g_gatzUnusedEyeSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzUnusedEyes, sizeof(g_gatzUnusedEyes)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzUnusedFaceCues, sizeof(g_gatzUnusedFaceCues)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzUnusedMouth, sizeof(g_gatzUnusedMouth)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzUnusedMouthSteps0, sizeof(g_gatzUnusedMouthSteps0)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzUnusedMouthSteps1, sizeof(g_gatzUnusedMouthSteps1)},
    {"DAT/ST3AT.BIN", (void *)&g_gatzGrampsShipSceneVariants, sizeof(g_gatzGrampsShipSceneVariants)},
    {0},
};
