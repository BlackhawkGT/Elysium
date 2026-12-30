#include "angles.h"
#include "area_transition.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_task_switch.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_departure_tables.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_46_event_data.h"
#include "stage_46_explosion_data.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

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

/* 0x800E8064 */
void Stage46Event3C_ExplodeAndFadeToWhite(EventScene *scene)
{
    uint8_t *fillScreen = &scene->actorTimeData.data.stage46Event3C.fillScreen;
    Model *model;
    unsigned int i;
    Stage46ExplosionSpot *spot;
    switch (scene->cueTime) {
        case 27:
            StartScreenFade(FADE_OUT_TO_WHITE, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            *fillScreen = 1;
        case 21:
        case 33:
            spot = g_stage46Event3CExplosionSpots;
            /* Counts down through zero, for 4 spawns. */
            i = 3;
            do {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->subtype = 0;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = spot->x;
                    model->position.components.y.parts.units = spot->y;
                    model->position.components.z.parts.units = spot->z;
                    model->spawn.values.spawnValue = spot->spawnValue;
                    model->spawn.values.spawnValue2 = 0;
                }
                spot++;
            } while (i-- > 0);
            break;
        case 22:
        case 28:
        case 34:
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 32);
            break;
    }
    if (g_screenFadeDirection == 0 && *fillScreen != 0) {
        EmitSolidColorPrimitive();
    }
}

/* 0x800E7BFC */
void Stage46Event3C_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage46Event3CCameraScript, g_stage46Event3CTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(256);
            player->position.components.y.value = 0;
            player->position.components.z.value = WORLD_UNITS(-176);
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            ZeroWordRange(&scene->actorTimeData.data.words[0], &scene->actorTimeData.data.words[3]);
            AdvanceEventSceneTimeline();
            PlaySoundAlways(MUSIC_NINO_ISLAND_DEFENSE_PLATFORM);
            QueueVoiceClipSeek(1);
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            QueueDiscVoiceClip(1);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.stage46Event3C.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}
