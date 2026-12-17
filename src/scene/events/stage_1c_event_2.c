#include "stage_1c_spawns.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_1c_event_data.h"
#include "townsperson.h"
#include "world_functions.h"
#include "game_player_animation.h"

/* 0x800F1078 */
void Stage1CEvent_Part4Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            RemoveEventEntity(g_stage1CEventWeatherParticles);
            SpawnEventEntity(&g_stage1CEventPart4Entities.weatherParticles);
            SpawnEventEntity(&g_stage1CEventPart4Entities.sera);
            SpawnEventEntity(&g_stage1CEventPart4Entities.geetzHumanForm);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 190) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F04B0 */
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}
