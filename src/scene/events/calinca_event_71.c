#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "calinca_event_71_steps.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "main_calls.h"
#include "main_resource_updates.h"
#include "main_tables.h"
#include "main_task_switch.h"
#include "main_video_task.h"

/* 0x800E78C8 */
void CalincaEvent71_FadeOutAndRestartMainFlow(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                EmitSolidColorPrimitive();
            }
            scene->phase++;
        case 1:
            EmitSolidColorPrimitive();
            if (g_screenFadeDirection == 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                scene->phase++;
                StopSoundEffects();
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
            break;
        case 2:
            EmitSolidColorPrimitive();
            if (g_screenFadeDirection != 0) {
                return;
            }
            RestoreSceneControlLock();
            FinishEventScene();
            g_mainFlowStateAll = 0x10005;
            RestartCurrentTask(MainFlowTaskLoop);
            return;
    }
}

/* 0x800E7790 */
void CalincaEvent71_StartTimeline(EventScene *scene)
{
    BeginEventSceneTimeline(g_calincaEvent71CameraScript, g_calincaEvent71Timeline);
    ResetSceneViewState();
    EVENT_START_STEP(scene, 1);
    scene->cuePhase = 128;
    AdvanceEventSceneTimeline();
}

/* 0x800E77E0 */
void CalincaEvent71_RunTimelineFadingToWhite(EventScene *scene)
{
    void (*playCue)(void *scene);
    uint32_t brightness;
    if (scene->cuePhase < 252) {
        scene->cuePhase += 2;
        brightness = scene->cuePhase;
        EmitTexturedScreenPrimitive(0x22000000u | brightness | (brightness << 8) | (brightness << 16));
    } else {
        EmitTexturedScreenPrimitive(0x22ffffff);
        if (scene->cueSubPhase == 0) {
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            scene->cueSubPhase++;
        }
    }
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        EVENT_START_STEP(scene, 2);
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FD2EC */
SceneWord g_calincaEvent71CameraScript[7] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_FOLLOWS_PLAYER,
    SCENE_FOCUS_ON_PLAYER(0, -128, 0),
    SCENE_END,
};

/* 0x800FD308 */
EventStep g_calincaEvent71Timeline[2] = {
    EVENT_STEP(0, 0, 120, DoNothing),
    EVENT_END,
};
