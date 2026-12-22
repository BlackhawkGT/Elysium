#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "manda_event_14.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "world_units.h"

/* 0x800F06FC */
void MandaEvent14_FadeOutAtCueTime304(EventScene *scene)
{
    if (scene->cueTime == 304) {
        scene->flags |= EVENT_SKIP_LOCKED;
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800F0698 */
void RequestIdleAnimationOnce(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        scene->cuePhase++;
    }
}

/* 0x800F031C */
void MandaEvent14_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_mandaEvent14CameraScript, g_mandaEvent14Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-2448);
            player->position.components.y.value = WORLD_UNITS(-2049);
            player->position.components.z.value = WORLD_UNITS(2752);
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            QueueVoiceClipSeek(5);
            AdvanceEventSceneTimeline();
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
            QueueDiscVoiceClip(5);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.voiceScene.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F0524 */
void MandaEvent14_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player;
    int streamState;
    switch (scene->phase) {
        case 0:
            scene->flags |= EVENT_SKIP_LOCKED;
            streamState = IsCurrentStreamPlaying();
            if (streamState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            streamState = IsCurrentStreamStopped();
            if (streamState != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x12;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = -272;
            transition->posZ = -3072;
            transition->angle = 2048;
            if ((scene->flags & EVENT_SKIPPED) != 0) {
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
                player = &g_player;
                player->airborne = 0;
                player->flags |= ENTITY_VISIBLE;
                FinishEventScene();
            }
    }
}

/* 0x800F06E4 */
void MandaEvent14_DoNothing(void *unused)
{
}

/* 0x800F06EC */
void MandaEvent14_DoNothing2(void *unused)
{
}

/* 0x800F06F4 */
void MandaEvent14_DoNothing3(void *unused)
{
}

/* JP 0x800F488C; US 0x800F4E0C */
EventStep g_mandaEvent14Timeline[6] = {
    EVENT_STEP(0, 0, 310, RequestIdleAnimationOnce),         EVENT_STEP(0, 1, 440, MandaEvent14_DoNothing),
    EVENT_STEP(0, 2, 295, MandaEvent14_DoNothing2),          EVENT_STEP(0, 3, 280, MandaEvent14_DoNothing3),
    EVENT_STEP(0, 4, 305, MandaEvent14_FadeOutAtCueTime304), EVENT_END,
};
