#include "barrell_opening_work.h"
#include "tron_story.h"

void Reporter_Stage03_ApplyDemoSceneCues(Actor *self, EventScene *scene);

/* 0x800F5D58 */
ActorSceneFunc g_reporterStage03Variants[] = {
    Reporter_Stage03_ApplyDemoSceneCues,
};

void Reporter_Stage02_SetTrackOnSceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene);

/* 0x800F125C */
BarrellSceneFunc g_reporterStage02Scripts[] = {
    Reporter_Stage02_SetTrackOnSceneCues,
};

/* 0x800F1250 */
CollisionShape g_reporterStage02CollisionShape = { -32, 32, -160, 0, -32, 32 };

FaceStep g_reporterStage02PartSwap0[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

FaceStep g_reporterStage02PartSwap1[1] = {
    /* 0 */ FACE_SHOW_STOP(1, 1),
};

FaceStep g_reporterStage02PartSwap2[6] = {
    /* 0 */ FACE_SHOW(1, 3),
    /* 1 */ FACE_SHOW(0, 2),
    /* 2 */ FACE_SHOW(1, 2),
    /* 3 */ FACE_SHOW(0, 3),
    /* 4 */ FACE_SHOW(1, 3),
    /* 5 */ FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1280 */
FaceAnimation g_reporterStage02PartSwaps[3] = {
    g_reporterStage02PartSwap0,
    g_reporterStage02PartSwap1,
    g_reporterStage02PartSwap2,
};
