#include "entity_spawn.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

extern EntitySpawn g_saulKadaRuinsEvent45Entities[];

/* 0x80107B78 */
SceneWord g_saulKadaRuinsEvent45CameraScript[63] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(420, -1088, 3447),
    SCENE_CAMERA_ANGLE(240, 384, 704),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 40, 396, -1088, 2021),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 40, 240, 384, 704),
    SCENE_SPAWN(g_saulKadaRuinsEvent45Entities),
    SCENE_SPAWN(&g_saulKadaRuinsEvent45Entities[1]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent45Entities[2]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent45Entities[3]),
    SCENE_SPAWN(&g_saulKadaRuinsEvent45Entities[4]),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(646, -928, 3097),
    SCENE_CAMERA_ANGLE(192, 4032, 704),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(504, -1184, 3133),
    SCENE_CAMERA_ANGLE(2048, 160, 688),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(646, -928, 3097),
    SCENE_CAMERA_ANGLE(192, 4032, 704),
    SCENE_END,
};

void SaulKadaRuinsEvent45_StartAndPlayVoice(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent45_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80107CE0 */
EventSceneStepFunc g_saulKadaRuinsEvent45Steps[] = {
    SaulKadaRuinsEvent45_StartAndPlayVoice,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent45_RespawnEntitiesAndFinish,
};
