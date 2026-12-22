#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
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
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "saul_kada_event_5d.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E7BE8 */
void SaulKadaEvent5D_PlayPlayerAnimations82To84(EventScene *scene)
{
    switch (scene->cueTime) {
        case 500:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 575:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 925:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            return;
    }
}

/* 0x800E7948 */
void SaulKadaEvent5D_FadeMusicAndPlayVoice(EventScene *scene)
{
    uint8_t sceneFlags;
    switch (scene->cuePhase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNEL_MUSIC, 819, 0);
            scene->cuePhase++;
            return;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNEL_MUSIC) != 0) {
                QueueDiscFile(0x105);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && scene->cueTime >= 45) {
                PlayVoiceClip(0xd);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                sceneFlags = scene->flags;
                scene->actorTimeData.data.saulKadaVoice.voiceStarted = 1;
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E7A8C */
void SaulKadaEvent5D_ComeThroughDoorAndRun(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime == 8) {
                PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 38) {
                PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 58) {
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (player->position.components.z.parts.units < 1920 && (signed char)player->animationPose == 3) {
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
    }
}

/* 0x800E7A70 */
void SaulKadaEvent5D_ResetCuePhases(EventScene *scene)
{
    switch (scene->cueTime) {
        case 1:
            EVENT_RESET_CUE_PHASES(scene);
            break;
    }
}

/* 0x800E7618 */
void SaulKadaEvent5D_StartAndHidePlayer(EventScene *scene)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_saulKadaEvent5DCameraScript, g_saulKadaEvent5DTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            player->scene.rotationOffset[0] = 0;
            player->scene.rotationOffset[1] = 0;
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->player.position.components.x.value = 0;
            player->player.position.components.y.value = 0;
            player->player.position.components.z.value = 0xfc00000;
            player->player.rotation.heading = 0;
            player->player.flags &= ~ENTITY_VISIBLE;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            AdvanceEventSceneTimeline();
            scene->phase++;
            break;
        case 1:
            break;
        default:
            return;
    }
    if (TryEnterPlayerEventState() == 0) {
        EVENT_START_STEP(scene, 1);
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800E77B8 */
void SaulKadaEvent5D_SpawnBlitzkriegAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
            }
            return;
        case 2:
            scene->phase++;
            return;
        case 3:
            if (g_screenFadeDirection == 0) {
                if (scene->flags & EVENT_SKIPPED) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                SpawnStageEntity(g_saulKadaEvent5DBlitzkrieg);
                SpawnStageEntity(&g_saulKadaEvent5DMudPatch);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->flags |= ENTITY_VISIBLE;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0xa000000;
                player->rotation.heading = 0;
                player->airborne = 0;
                /* -1 clears the pending voice clip seek. */
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                PlaySoundAlways(MUSIC_BLITZKRIEG_BATTLE);
            }
    }
}

/* 0x800E771C */
void SaulKadaEvent5D_RunSkippableTimeline(EventScene *scene)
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
        SaulKadaEvent5D_SpawnBlitzkriegAndFinish(scene);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FDFC8 */
SceneWord g_saulKadaEvent5DCameraScript[137] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(&g_saulKadaEvent5DBlitzkrieg[1]),
    SCENE_SPAWN(&g_saulKadaEvent5DBlitzkrieg[2]),
    SCENE_SPAWN(&g_saulKadaEvent5DBlitzkrieg[3]),
    SCENE_SPAWN(&g_saulKadaEvent5DBlitzkrieg[4]),
    SCENE_SPAWN(&g_saulKadaEvent5DBlitzkrieg[5]),
    SCENE_FOCUS_AT(-1328, -1740, -1740),
    SCENE_CAMERA_ANGLE(412, 369, 246),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-468, -688, -606),
    SCENE_CAMERA_ANGLE(172, 3985, 246),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 95, -468, -445, -606),

    SCENE_AT_CUE(1, 105),
    SCENE_FOCUS_AT(-416, -437, -418),
    SCENE_CAMERA_ANGLE(500, 4085, 234),

    SCENE_AT_CUE(1, 1739),
    SCENE_FOCUS_AT(-390, -429, -418),
    SCENE_CAMERA_ANGLE(240, 3969, 254),

    SCENE_AT_CUE(2, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-416, -437, -418),
    SCENE_CAMERA_ANGLE(500, 3921, 230),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(-381, -385, -416),
    SCENE_CAMERA_ANGLE(129, 173, 706),

    SCENE_AT_CUE(5, 0),
    SCENE_REMOVE(&g_saulKadaEvent5DBlitzkrieg[2]),
    SCENE_REMOVE(&g_saulKadaEvent5DBlitzkrieg[3]),
    SCENE_REMOVE(&g_saulKadaEvent5DBlitzkrieg[4]),
    SCENE_REMOVE(&g_saulKadaEvent5DBlitzkrieg[5]),
    SCENE_FOCUS_AT(370, -224, 3708),
    SCENE_CAMERA_ANGLE(2328, 4060, 246),

    SCENE_AT_CUE(5, 68),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 72, 618, -224, 2360),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 72, 2416, 4052, 246),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(-18, -902, 862),
    SCENE_CAMERA_ANGLE(2034, 4048, 246),

    SCENE_AT_CUE(7, 0),
    SCENE_FOCUS_AT(418, -808, 240),
    SCENE_CAMERA_ANGLE(3770, 272, 918),

    SCENE_AT_CUE(7, 500),
    SCENE_FOCUS_AT(164, -84, 1958),
    SCENE_CAMERA_ANGLE(2242, 3910, 166),

    SCENE_AT_CUE(8, 0),
    SCENE_FOCUS_AT(0, -560, 1210),
    SCENE_CAMERA_ANGLE(2048, 54, 166),

    SCENE_AT_CUE(8, 285),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 10, 0, -560, 890),
    SCENE_END,
};

/* JP 0x800FE1EC; US 0x800FE0C4 */
EventStep g_saulKadaEvent5DTimeline[10] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaEvent5D_FadeMusicAndPlayVoice),
    EVENT_STEP(0, 1, 1840, SaulKadaEvent5D_DoNothing),
    EVENT_STEP(0, 2, 1064, SaulKadaEvent5D_DoNothing2),
    EVENT_STEP(0, 3, 165, SaulKadaEvent5D_DoNothing3),
    EVENT_STEP(0, 4, 55, SaulKadaEvent5D_ResetCuePhases),
    EVENT_STEP(0, 5, 565, SaulKadaEvent5D_ComeThroughDoorAndRun),
    EVENT_STEP(0, 6, 385, SaulKadaEvent5D_PlacePlayer),
    EVENT_STEP(0, 7, 1015, SaulKadaEvent5D_PlayPlayerAnimations82To84),
    EVENT_STEP(0, 8, 330, SaulKadaEvent5D_DoNothing4),
    EVENT_END,
};

/* 0x800E7BC8 */
void SaulKadaEvent5D_PlacePlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        g_playerPosZ.parts.units = 1664;
    }
}
