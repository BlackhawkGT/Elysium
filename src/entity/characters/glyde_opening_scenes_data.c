#include "glyde_opening_scenes.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "entity_helpers.h"
#include "scalar_types.h"

void Glyde_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Glyde_OpeningPart2_TalkOnCue11(Actor *self, EventScene *scene);

/* 0x800F110C */
SceneActorFunc g_glydeOpeningPart1Scenes[] = {
    Glyde_ApplySceneCues,
};

/* 0x800F5AD8 */
ActorSceneFunc g_glydeOpeningPart2Variants[] = {
    Glyde_OpeningPart2_TalkOnCue11,
};

void Glyde_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F38D8 */
ActorFunc g_glydeAfterForbiddenIslandStates[] = {
    Glyde_AfterForbiddenIsland_Init,
    Glyde_AfterForbiddenIsland_RunVariantSceneStep,
    RemoveActorState,
};

/* 0x800F62A8 */
SceneActorData *g_glydeMotionTrack = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_glyde_opening_scenes_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1Scenes, sizeof(g_glydeOpeningPart1Scenes)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2Variants, sizeof(g_glydeOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandStates, sizeof(g_glydeAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeMotionTrack, sizeof(g_glydeMotionTrack)},
    {0},
};
