#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

/* 0x8010412C */
EntitySpawn g_calincaRuinsEvent4ARimblemenji = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4D, 0, 2, 0, { 0, 0, 0, 0 }, 0, -512, 0, 0
};

/* 0x80104140 */
EntitySpawn g_calincaRuinsEvent4AStageEntities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4D, 0, 1, 0, { 0, 0, 0, 0 }, 0, -512, 0, 0 },
};

/* 0x80104154 */
SceneWord g_calincaRuinsEvent4ACameraScript[34] = {
    SCENE_AT_FRAME(0),
    SCENE_PLACE_PLAYER(0, -512, -2048, 2048),
    SCENE_FOCUS_AT(0, -752, -2304),
    SCENE_CAMERA_ANGLE(0, 0, 512),

    SCENE_AT_CUE(0, 20),
    SCENE_GLIDE_FOCUS(GLIDE_SPEED_UP, 100, 0, -752, -512),

    SCENE_AT_CUE(0, 140),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 60, 0, -320, 512),

    SCENE_AT_CUE(0, 200),
    SCENE_FOCUS_AT(-514, -1920, 832),
    SCENE_CAMERA_ANGLE(1792, 448, 512),
    SCENE_END,
};

void CalincaRuinsEvent4A_StartAndFadeMusic(EventScene *scene);
void RunEventTimelineDimOnSkip_EndAtPhase1(EventScene *scene);
void CalincaRuinsEvent4A_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x801041EC */
EventSceneStepFunc g_calincaRuinsEvent4ASteps[] = {
    CalincaRuinsEvent4A_StartAndFadeMusic,
    RunEventTimelineDimOnSkip_EndAtPhase1,
    CalincaRuinsEvent4A_RespawnEntitiesAndFinish,
};
