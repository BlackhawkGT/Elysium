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
#include "area_transition.h"
#include "nino_defense_events.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "dialogue_event.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "message_data.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "save_state_views.h"
#include "stage57_scene.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_video_task.h"

/* 0x800FBB68 */
void NinoEvent36_FadeOutStreams(EventScene *scene)
{
    scene->cuePhase = 0;
    if (scene->cueTime == 100) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
    }
}

/* 0x800FBBA0 */
void NinoEvent36_TalkThenWalkOff(EventScene *scene)
{
    uint8_t *track;
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            track = (uint8_t *)&scene->playerFace;
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 1, 0);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 45) {
                scene->cuePhase++;
                SetEyeAnimation(&scene->playerFace, 2, 0);
            }
            break;
        case 2:
            if (scene->cueTime == 80) {
                scene->cuePhase++;
                SetMouthAnimation(&scene->playerFace, 0, 0);
            }
            break;
        case 3:
            if (scene->cueTime == 84) {
                scene->cuePhase++;
            }
            break;
        case 4:
            if (scene->cueTime == 90) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                SetEyeAnimation(&scene->playerFace, 3, 0);
                scene->cuePhase++;
            }
            break;
        case 5:
            if (scene->cueTime == 410) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                SetEyeAnimation(track, 4, 0);
                SetMouthAnimation(track, 1, 0);
                scene->cuePhase++;
            }
            break;
        case 6:
            if (player->animationFrame >= 11) {
                MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, 320);
            }
            if (((signed char)player->animationStatus & ANIMATION_FINISHED) != 0) {
                player->rotation.heading += 2048;
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 7:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -320);
            break;
    }
    if (scene->cueTime == 440) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800FB7E0 */
void NinoEvent36_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetMessageBox(4, 1);
            BeginEventSceneTimeline(g_ninoEvent36CameraScript, g_ninoEvent36Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xf6800000;
            player->position.components.y.value = 0xf7ff0000;
            player->position.components.z.value = 0x2000000;
            player->rotation.heading = 0;
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                InitializeDualMotionTrack(track, g_ninoEvent36PlayerEyeAnimations, g_ninoEvent36PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                AdvanceEventSceneTimeline();
                scene->phase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(6);
            scene->phase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FBA04 */
void NinoEvent36_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x19;
            transition->area = 0;
            transition->posX = -640;
            transition->posY = -2049;
            transition->posZ = -1664;
            transition->angle = 2048;
            if (scene->flags & EVENT_SKIPPED) {
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            } else {
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
            }
            scene->phase++;
            return;
        case 3:
            if ((transition->state == 0) && (g_screenFadeDirection == 0)) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_player.airborne = 0;
                /* -1 clears the pending voice clip seek. */
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* JP 0x80107D28; US 0x80107D4C */
EventStep g_ninoEvent36Timeline[3] = {
    EVENT_STEP(0, 0, 155, NinoEvent36_FadeOutStreams),
    EVENT_STEP(0, 1, 450, NinoEvent36_TalkThenWalkOff),
    EVENT_END,
};
