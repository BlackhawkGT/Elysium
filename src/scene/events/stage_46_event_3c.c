#include "area_transition.h"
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
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_task_switch.h"
#include "main_video_task.h"

void Stage46Event3C_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800E7D7C */
void Stage46Event3C_RunTimelineSkipToWhite(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            cueFunction(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_OUT_TO_WHITE, 0);
            EVENT_START_STEP(scene, 2);
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        EVENT_START_STEP(scene, 2);
        Stage46Event3C_FadeOutAndRestartMainFlow(scene);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E7E18 */
void Stage46Event3C_FadeOutAndRestartMainFlow(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                EmitSolidColorPrimitive();
            }
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                EmitSolidColorPrimitive();
            }
            if (IsCurrentStreamStopped() != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                EmitSolidColorPrimitive();
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->phase++;
                return;
            }
            break;
        case 3:
            EmitSolidColorPrimitive();
            if (g_screenFadeDirection == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_player.airborne = 0;
                g_playerFlags |= ENTITY_VISIBLE;
                FinishEventScene();
                g_mainFlowStateAll = 0x10005;
                RestartCurrentTask(MainFlowTaskLoop);
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_player.airborne = 0;
                g_playerFlags |= ENTITY_VISIBLE;
                FinishEventScene();
                g_mainFlowStateAll = 0x10005;
                RestartCurrentTask(MainFlowTaskLoop);
            }
            break;
    }
}

/* 0x800E7FF4 */
void Stage46Event3C_ChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 19) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x46;
        transition->area = 1;
        transition->posX = 32;
        transition->posY = -3424;
        transition->posZ = 308;
        transition->angle = ANGLE_270;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        scene->actorTimeData.data.stage46Event3C.fillScreen = 0;
    }
}
