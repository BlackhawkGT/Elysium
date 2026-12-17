#include "scene_actors.h"
#include "state_tables.h"
#include "camerawoman_stage03.h"
#include "collision_shape.h"

void Camerawoman_ApplySceneCues(Actor *self, SceneActorAnimationData *motion, EventScene *scene);

/* 0x800F1298 */
SceneActorAnimationFunc g_camerawomanStage02Scenes[] = {
    Camerawoman_ApplySceneCues,
};

void Camerawoman_Stage03_AnimateAndMoveOnCues(Actor *self, EventScene *scene);

/* 0x800F5D68 */
ActorSceneFunc g_camerawomanStage03Variants[] = {
    Camerawoman_Stage03_AnimateAndMoveOnCues,
};

/* 0x800F128C */
CollisionShape g_camerawomanStage02CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5D5C */
CollisionShape g_camerawomanStage03CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_camerawoman_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_camerawomanStage02CollisionShape, sizeof(g_camerawomanStage02CollisionShape)},
    {"DAT/ST02T.BIN", (void *)&g_camerawomanStage02Scenes, sizeof(g_camerawomanStage02Scenes)},
    {"DAT/ST03T.BIN", (void *)&g_camerawomanStage03CollisionShape, sizeof(g_camerawomanStage03CollisionShape)},
    {"DAT/ST03T.BIN", (void *)&g_camerawomanStage03Variants, sizeof(g_camerawomanStage03Variants)},
    {0},
};
