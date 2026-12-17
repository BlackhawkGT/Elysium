#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "nino_ruins_event_5f.h"
#include "flag_names.h"
#include "game_globals.h"
#include "player.h"
#include "player_struct.h"
#include "scene_functions.h"
#include "area_transition.h"
#include "main_disc.h"
#include "player_views.h"
#include "screen_fade_state.h"
#include "world_units.h"
#include "message_functions.h"
#include "scene_data.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"

/* 0x800E86F8 */
void NinoRuinsEvent5F_WaitUnderwater(EventScene *scene)
{
    if (scene->cuePhase == 0 && scene->cueTime == 220) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E8820 */
void NinoRuinsEvent5F_Wait(EventScene *scene)
{
    if (scene->cuePhase == 0 && scene->cueTime == 200) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E8864 */
void NinoRuinsEvent5F_WaitAndFinish(EventScene *scene)
{
    if (scene->cuePhase == 0 && scene->cueTime == 80) {
        EVENT_START_STEP(scene, 2);
        NinoRuinsEvent5F_RemoveMidosusAndFinish(scene);
    }
}

/* 0x800E877C */
void NinoRuinsEvent5F_WalkPlayerIn(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -512);
            if (scene->cueTime == 20) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E81D4 */
void NinoRuinsEvent5F_StartAndPlayVoice(EventScene *scene)
{
    void *track;
    int result;
    switch (scene->phase) {
        case 0:
            if (*(signed char *)&g_playerUnderwater == 1) {
                BeginEventSceneTimeline(g_ninoRuinsEvent5FUnderwaterCameraCommands,
                                        g_ninoRuinsEvent5FUnderwaterTimeline);
            } else {
                BeginEventSceneTimeline(g_ninoRuinsEvent5FCameraCommands, g_ninoRuinsEvent5FTimeline);
            }
            ResetSceneViewState();
            {
                PlayerValues *player = PLAYER_DATA(&g_player);
                player->player.previousTurnQuarter = 0;
                player->player.turnQuarter = 0;
                player->scene.rotationOffset[0] = 0;
                player->scene.rotationOffset[1] = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->player.position.components.x.parts.units = -2336;
                player->player.position.components.y.parts.units = 0;
                player->player.position.components.z.parts.units = 0;
                player->player.rotation.heading = 3072;
                ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            }
            scene->phase = 1;
            AdvanceEventSceneTimeline();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_ninoRuinsEvent5FPlayerEyeAnimations,
                                          g_ninoRuinsEvent5FPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x12);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x12);
                scene->phase++;
                return;
            }
            break;
        case 4:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* JP 0x800FC09C; US 0x800FC230 */
EventStep g_ninoRuinsEvent5FTimeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoRuinsEvent5F_WalkPlayerIn),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, NinoRuinsEvent5F_Wait),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, NinoRuinsEvent5F_WaitAndFinish),
    EVENT_END,
};

/* 0x800E84C4 */
void NinoRuinsEvent5F_RemoveMidosusAndFinish(EventScene *scene)
{
    int musicState;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            musicState = IsCurrentStreamPlaying();
            if (musicState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            }
        case 1:
            musicState = IsCurrentStreamStopped();
            if (musicState != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeState.direction == 0) {
                ResetAllMessageBoxes(0);
                if ((signed char)g_player.underwater == 1) {
                    RemoveEventEntity(&g_ninoRuinsEvent5FUnderwaterMidosus[0]);
                    RemoveEventEntity(&g_ninoRuinsEvent5FUnderwaterMidosus[1]);
                    RemoveEventEntity(&g_ninoRuinsEvent5FUnderwaterMidosus[2]);
                } else {
                    RemoveEventEntity(&g_ninoRuinsEvent5FMidosus[0]);
                    RemoveEventEntity(&g_ninoRuinsEvent5FMidosus[1]);
                    RemoveEventEntity(&g_ninoRuinsEvent5FMidosus[2]);
                }
                scene->phase = 3;
                if (g_screenFadeState.overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 3:
            g_player.rotation.heading = 3072;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_player.flags |= ENTITY_VISIBLE;
            FinishEventScene();
            PlaySoundAlways(MUSIC_NINO_RUINS);
    }
}
