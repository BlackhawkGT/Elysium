#include "bluecher_scenes.h"
#include "callback_adapters.h"
#include "character_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "face_animation.h"
#include "scalar_types.h"

void TreasureChest_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Bluecher_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Bluecher_SceneAnimation18To19(Actor *self);
void Bluecher_SceneAnimation8To9(Actor *self);
void Bluecher_SceneAnimation10To11(Actor *self);
void Bluecher_SceneWalkAnimation15To16(Actor *self);
void Bluecher_SceneAnimation0To2(Actor *self);
void Bluecher_SceneAnimation3To4(Actor *self);
void Bluecher_SceneAnimation5To7(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue1(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant0_DropToFloorOnCue2(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant1_StartAnimation10OnCue0(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant1_TalkOnCue1(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue1(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue2(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue3(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue4(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue5(Actor *self);
void SeraSecondFormScene_Run(Actor *self, EventScene *scene);

/* 0x800F0F1C */
SceneActorFunc g_bluecherOpeningPart1Scenes[] = {
    TreasureChest_ApplySceneCues,
    Bluecher_ApplySceneCues,
};

/* 0x800F33AC */
ActorFunc g_bluecherVariant0SceneSteps[] = {
    Bluecher_SceneAnimation18To19,
};

/* 0x800F33B0 */
ActorFunc g_bluecherVariant1SceneSteps[] = {
    0,
    0,
    Bluecher_SceneAnimation8To9,
    0,
    Bluecher_SceneAnimation10To11,
    0,
    Bluecher_SceneAnimation12To14,
    Bluecher_SceneWalkAnimation15To16,
};

/* 0x800F33D0 */
ActorFunc g_bluecherVariant2SceneSteps[] = {
    Bluecher_SceneAnimation0To2,
    Bluecher_SceneAnimation3To4,
    Bluecher_SceneAnimation5To7,
};

/* 0x800F4410 */
ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant0SceneSteps[] = {
    GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue0,
    GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue1,
    GeetzHumanForm_AfterForbiddenIsland_Variant0_DropToFloorOnCue2,
};

/* 0x800F441C */
ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant1SceneSteps[] = {
    GeetzHumanForm_AfterForbiddenIsland_Variant1_StartAnimation10OnCue0,
    GeetzHumanForm_AfterForbiddenIsland_Variant1_TalkOnCue1,
};

/* 0x800F4424 */
ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant2SceneSteps[] = {
    0,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue1,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue2,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue3,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue4,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue5,
};

/* 0x801010F0 */
ActorSceneFunc g_seraSecondFormCutsceneActors[] = {
    SeraSecondFormScene_Run,
};

void Bluecher_InitWithDualMotion(Actor *self, EventScene *scene);
void Bluecher_OpeningPart2_Variant0(Actor *self, EventScene *scene);
void Bluecher_OpeningPart2_Variant1(Actor *self, EventScene *scene);
void Bluecher_OpeningPart2_Variant2(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_Init(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_RunVariant(Actor *self, EventScene *scene);

/* 0x800F1D8C */
ActorSceneFunc g_bluecherAfterGeetzBattleVariants[] = {
    Bluecher_InitWithDualMotion,
};

/* 0x800F5798 */
ActorSceneFunc g_bluecherOpeningPart2Variants[] = {
    Bluecher_OpeningPart2_Variant0,
    Bluecher_OpeningPart2_Variant1,
    Bluecher_OpeningPart2_Variant2,
};

/* 0x800F908C */
Handler g_bluecherSulphurBottomStates[] = {
    Bluecher_SulphurBottom_Init,
    Bluecher_SulphurBottom_RunVariant,
    RemoveActorState,
};

extern ActorFunc g_bluecherVariant0SceneSteps[];
extern ActorFunc g_bluecherVariant1SceneSteps[];
extern ActorFunc g_bluecherVariant2SceneSteps[];

/* 0x800F33DC */
ActorFunc *g_bluecherSceneSteps[] = {
    g_bluecherVariant0SceneSteps,
    g_bluecherVariant1SceneSteps,
    g_bluecherVariant2SceneSteps,
};

void Bluecher_Ending_Init(Actor *self, void *scene);
void Bluecher_Ending_RunStep(Actor *self, void *scene);

/* 0x800F1FC4 */
ActorDataFunc g_bluecherEndingStates[] = {
    Bluecher_Ending_Init,
    Bluecher_Ending_RunStep,
    RemoveActorFromDataState,
};

/* 0x800F1F4C */
CollisionShape g_bluecherEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1F58 */
CollisionCylinder g_bluecherEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F35D0 */
FaceCue g_bluecherSceneAnimation8To9EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F35D8 */
FaceCue g_bluecherSceneAnimation8To9MouthCues[10] = {
    { 0, 0, 0 },   { 30, 1, 0 },  { 90, 0, 0 },  { 108, 1, 0 }, { 188, 0, 0 },
    { 208, 1, 0 }, { 295, 0, 0 }, { 310, 1, 0 }, { 338, 0, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F3600 */
FaceCue g_bluecherSceneAnimation10To11EyeCues[3] = {
    { 0, 0, 0 },
    { 75, 3, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F360C */
FaceCue g_bluecherSceneAnimation10To11MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F364C */
FaceCue g_bluecherSceneWalkAnimation15To16EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3654 */
FaceCue g_bluecherSceneWalkAnimation15To16MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_bluecher_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1Scenes, sizeof(g_bluecherOpeningPart1Scenes)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2Variants, sizeof(g_bluecherOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneAnimation10To11EyeCues, sizeof(g_bluecherSceneAnimation10To11EyeCues)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneAnimation10To11MouthCues, sizeof(g_bluecherSceneAnimation10To11MouthCues)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneAnimation8To9EyeCues, sizeof(g_bluecherSceneAnimation8To9EyeCues)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneAnimation8To9MouthCues, sizeof(g_bluecherSceneAnimation8To9MouthCues)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneSteps, sizeof(g_bluecherSceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneWalkAnimation15To16EyeCues, sizeof(g_bluecherSceneWalkAnimation15To16EyeCues)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherSceneWalkAnimation15To16MouthCues, sizeof(g_bluecherSceneWalkAnimation15To16MouthCues)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherVariant0SceneSteps, sizeof(g_bluecherVariant0SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherVariant1SceneSteps, sizeof(g_bluecherVariant1SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_bluecherVariant2SceneSteps, sizeof(g_bluecherVariant2SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_geetzHumanFormAfterForbiddenIslandVariant0SceneSteps, sizeof(g_geetzHumanFormAfterForbiddenIslandVariant0SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_geetzHumanFormAfterForbiddenIslandVariant1SceneSteps, sizeof(g_geetzHumanFormAfterForbiddenIslandVariant1SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_geetzHumanFormAfterForbiddenIslandVariant2SceneSteps, sizeof(g_geetzHumanFormAfterForbiddenIslandVariant2SceneSteps)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomStates, sizeof(g_bluecherSulphurBottomStates)},
    {"DAT/ST52T.BIN", (void *)&g_bluecherAfterGeetzBattleVariants, sizeof(g_bluecherAfterGeetzBattleVariants)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingCollisionShape, sizeof(g_bluecherEndingCollisionShape)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingExtraCollisionShapes, sizeof(g_bluecherEndingExtraCollisionShapes)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingStates, sizeof(g_bluecherEndingStates)},
    {"DAT/ST5CT.BIN", (void *)&g_seraSecondFormCutsceneActors, sizeof(g_seraSecondFormCutsceneActors)},
    {0},
};
