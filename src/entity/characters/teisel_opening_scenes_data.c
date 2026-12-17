#include "entity_helpers.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "teisel_opening_scenes.h"
#include "tron_opening_scenes.h"
#include "collision_shape.h"
#include "face_animation.h"
#include "scalar_types.h"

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
ActorSceneFunc g_teiselGrampsShipSceneVariants[] = {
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_teisel_opening_scenes_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_teiselOpeningPart1CollisionShape, sizeof(g_teiselOpeningPart1CollisionShape)},
    {"DAT/ST02T.BIN", (void *)&g_teiselOpeningPart1Scenes, sizeof(g_teiselOpeningPart1Scenes)},
    {"DAT/ST03T.BIN", (void *)&g_teiselOpeningPart2CollisionShape, sizeof(g_teiselOpeningPart2CollisionShape)},
    {"DAT/ST03T.BIN", (void *)&g_teiselOpeningPart2Variants, sizeof(g_teiselOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_teiselAfterForbiddenIslandStates, sizeof(g_teiselAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_teiselMotionTrack, sizeof(g_teiselMotionTrack)},
    {"DAT/ST1CT.BIN", (void *)&g_teiselSceneAnimation13To14EyeCues, sizeof(g_teiselSceneAnimation13To14EyeCues)},
    {"DAT/ST1CT.BIN", (void *)&g_teiselSceneAnimation13To14MouthCues, sizeof(g_teiselSceneAnimation13To14MouthCues)},
    {"DAT/ST3AT.BIN", (void *)&g_teiselGrampsShipSceneVariants, sizeof(g_teiselGrampsShipSceneVariants)},
    {"DAT/ST3AT.BIN", (void *)&g_teiselTalkingCollisionShape, sizeof(g_teiselTalkingCollisionShape)},
    {0},
};
