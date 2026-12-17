#include "angles.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800E80D0 */
void SaulKadaEvent5E_FadeOutAtCueTime229(EventScene *scene)
{
    if (scene->cueTime == 229) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800E7ED8 */
void SaulKadaEvent5E_SwapModelsAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                QueueDiscFile(0x102);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x65);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x66);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x67);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x68);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x69);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x6a);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x6b);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x6c);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x6d);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x6e);
                SetGameFlag(FLAG_AREA_VISITED_BASE + 0x74);
                SetGameFlag(FLAG_AREA_VISITED_BASE + 0x75);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->position.components.x.value = 0;
                player->position.components.y.value = 0xff000000;
                player->position.components.z.value = 0x3000000;
                player->rotation.heading = 0;
                player->airborne = 0;
                g_playerFlags |= ENTITY_VISIBLE;
                SelectSpecialWeaponMode(0);
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                PlaySoundAlways(MUSIC_KIMOTOMA);
            }
    }
}

/* 0x800E7E3C */
void SaulKadaEvent5E_RunSkippableTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        EVENT_START_STEP(scene, 2);
        SaulKadaEvent5E_SwapModelsAndFinish(scene);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E7C90 */
void SaulKadaEvent5E_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_saulKadaEvent5ECameraScript, g_saulKadaEvent5ETimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x8800000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x8000000;
            player->rotation.heading = 1664;
            player->flags &= ~ENTITY_VISIBLE;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            AdvanceEventSceneTimeline();
            QueueVoiceClipSeek(0xe);
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                StartScreenFade(FADE_IN_FROM_WHITE_SLOWER, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0xe);
                scene->phase++;
                return;
            }
            break;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.voiceScene.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* JP 0x800FE37C; US 0x800FE254 */
EventStep g_saulKadaEvent5ETimeline[4] = {
    EVENT_STEP(0, 0, 1105, SaulKadaEvent5E_DoNothing),
    EVENT_STEP(0, 1, 185, SaulKadaEvent5E_DoNothing2),
    EVENT_STEP(0, 2, 230, SaulKadaEvent5E_FadeOutAtCueTime229),
    EVENT_END,
};
