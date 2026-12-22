#include "collision_shape.h"
#include "entity.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"

void Klaymoor_OpeningPart1_HoldPoseExceptOnCue9(Actor *self, SceneActorData *motion, EventScene *scene);
void Klaymoor_OpeningPart2_InitThenAnimate(Actor *self, EventScene *scene);

/* 0x800F133C */
SceneActorFunc g_klaymoorOpeningPart1Scenes[] = {
    Klaymoor_OpeningPart1_HoldPoseExceptOnCue9,
};

/* 0x800F5F14 */
ActorSceneFunc g_klaymoorOpeningPart2Variants[] = {
    Klaymoor_OpeningPart2_InitThenAnimate,
};

void Klaymoor_AfterForbiddenIsland_Init(Actor *self);
void Klaymoor_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self);

/* 0x800F41E0 */
ActorFunc g_klaymoorAfterForbiddenIslandStates[] = {
    Klaymoor_AfterForbiddenIsland_Init,
    Klaymoor_AfterForbiddenIsland_RunSceneStepAndAnimate,
    RemoveActorState,
};

/* 0x800F5F08 */
CollisionShape g_klaymoorOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62BC */
SceneActorData *g_klaymoorMotionTrack = 0;

/* 0x800F4240 */
FaceCue g_klaymoorAfterForbiddenIslandVariant1Cue1EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F4248 */
FaceCue g_klaymoorAfterForbiddenIslandVariant1Cue1MouthCues[1] = {
    { FACE_CUES_END, 0, 0 },
};

void Klaymoor_AfterForbiddenIsland_Variant1_TalkThenHideOnCue0(Actor *self);
void Klaymoor_AfterForbiddenIsland_Variant1_TalkOnCue1(Actor *self);
void Klaymoor_AfterForbiddenIsland_Variant1_WalkForwardOnCue4(Actor *self);

/* 0x800F41F0 */
ActorFunc g_klaymoorAfterForbiddenIslandVariant1SceneSteps[] = {
    Klaymoor_AfterForbiddenIsland_Variant1_TalkThenHideOnCue0, Klaymoor_AfterForbiddenIsland_Variant1_TalkOnCue1, 0, 0,
    Klaymoor_AfterForbiddenIsland_Variant1_WalkForwardOnCue4,
};

extern ActorFunc g_klaymoorAfterForbiddenIslandVariant0SceneSteps[];

/* 0x800F4204 */
ActorFunc *g_klaymoorAfterForbiddenIslandSceneSteps[] = {
    g_klaymoorAfterForbiddenIslandVariant0SceneSteps,
    g_klaymoorAfterForbiddenIslandVariant1SceneSteps,
};

/* 0x800F4228 */
FaceCue g_klaymoorAfterForbiddenIslandVariant0EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F4230 */
FaceCue g_klaymoorAfterForbiddenIslandVariant0MouthCues[1] = {
    { FACE_CUES_END, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_klaymoor_opening_scenes_data[] = {
    {"DAT/ST1CT.BIN", &g_klaymoorMotionTrack, sizeof(g_klaymoorMotionTrack)},
    {0},
};
