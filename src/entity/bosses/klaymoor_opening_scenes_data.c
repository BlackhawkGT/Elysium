#include "scene_actors.h"
#include "state_tables.h"
#include "entity_helpers.h"
#include "collision_shape.h"
#include "scalar_types.h"
#include "face_animation.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_klaymoor_opening_scenes_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_klaymoorOpeningPart1Scenes, sizeof(g_klaymoorOpeningPart1Scenes)},
    {"DAT/ST03T.BIN", (void *)&g_klaymoorOpeningPart2CollisionShape, sizeof(g_klaymoorOpeningPart2CollisionShape)},
    {"DAT/ST03T.BIN", (void *)&g_klaymoorOpeningPart2Variants, sizeof(g_klaymoorOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandStates, sizeof(g_klaymoorAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandVariant1Cue1EyeCues, sizeof(g_klaymoorAfterForbiddenIslandVariant1Cue1EyeCues)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandVariant1Cue1MouthCues, sizeof(g_klaymoorAfterForbiddenIslandVariant1Cue1MouthCues)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorMotionTrack, sizeof(g_klaymoorMotionTrack)},
    {0},
};
