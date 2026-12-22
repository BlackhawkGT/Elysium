#include "character_functions.h"
#include "collision_shape.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "teisel_opening_scenes.h"
#include "tron_opening_scenes.h"

void Teisel_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Teisel_AfterForbiddenIsland_Init(Actor *self);
void Teisel_AfterForbiddenIsland_RunVariantSceneStep(Actor *self);
void Teisel_RunTalkingSceneFromAnimation0(Actor *self, EventScene *scene);
void Teisel_RunTalkingSceneFromAnimation1(Actor *self, EventScene *scene);
void Teisel_OpeningPart2_TalkOnCue11(Actor *self, EventScene *scene);

/* 0x800F11BC */
SceneActorFunc g_teiselOpeningPart1Scenes[] = {
    Teisel_ApplySceneCues,
};

/* 0x800F3A3C */
ActorFunc g_teiselAfterForbiddenIslandStates[] = {
    Teisel_AfterForbiddenIsland_Init,
    Teisel_AfterForbiddenIsland_RunVariantSceneStep,
    RemoveActorState,
};

/* 0x800F53E0 */
ActorSceneFunc g_teiselSulphurBottomSceneVariants[] = {
    Teisel_RunTalkingSceneFromAnimation0,
    Teisel_RunTalkingSceneFromAnimation1,
};

/* 0x800F5CD4 */
ActorSceneFunc g_teiselOpeningPart2Variants[] = {
    Teisel_OpeningPart2_TalkOnCue11,
};

/* 0x800F11B0 */
CollisionShape g_teiselOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F3CD4 */
FaceCue g_teiselSceneAnimation13To14EyeCues[2] = {
    { 0, 5, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3CDC */
FaceCue g_teiselSceneAnimation13To14MouthCues[18] = {
    { 0, 10, 0 },   { 77, 4, 0 },   { 95, 0, 0 },   { 118, 10, 0 }, { 145, 0, 0 },  { 160, 10, 0 },
    { 214, 0, 0 },  { 234, 10, 0 }, { 258, 0, 0 },  { 270, 10, 0 }, { 320, 13, 0 }, { 330, 0, 0 },
    { 350, 10, 0 }, { 380, 0, 0 },  { 395, 10, 0 }, { 436, 4, 0 },  { 448, 0, 0 },  { FACE_CUES_END, 0, 0 },
};

/* 0x800F53E8 */
CollisionShape g_teiselTalkingCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5CD8 */
CollisionShape g_teiselOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62AC */
SceneActorData *g_teiselMotionTrack = 0;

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

/* 0x800F3BE4 */
FaceCue g_teiselSceneAnimation17EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3BEC */
FaceCue g_teiselSceneAnimation17MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_teisel_opening_scenes_data[] = {
    {"DAT/ST1CT.BIN", &g_teiselMotionTrack, sizeof(g_teiselMotionTrack)},
    {0},
};
