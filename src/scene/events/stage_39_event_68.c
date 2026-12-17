#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "late_scene_entry_steps.h"
#include "player_struct.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "player_functions.h"
#include "main_disc.h"
#include "screen_fade_state.h"
#include "message_functions.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800ECD9C */
void Stage39Event68_RunTimelineThenFadeOut(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            scene->counter = 0;
        case 1:
            switch (scene->counter) {
                case 0:
                    break;
                case 350:
                    scene->phase++;
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    break;
            }
            if (TrySkipEventScene() == 0 || g_drawBufferIndex == 0) {
                break;
            }
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
            break;
        case 2:
            if (g_screenFadeDirection != 0) {
                break;
            }
            EVENT_START_STEP(scene, 2);
            break;
    }
    AdvanceEventSceneTimeline();
    scene->counter++;
}

/* 0x800ECC50 */
void Stage39Event68_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = WORLD_UNITS(128);
                player->position.components.y.value = 0;
                player->position.components.z.value = WORLD_UNITS(64);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x1d);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x1d);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_stage39Event68CameraScript, g_stage39Event68Timeline);
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
}

/* 0x800ECE9C */
void Stage39Event68_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    uint8_t *playerFlags = &g_playerFlags;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x1f;
                transition->area = 0;
                transition->posX = 64;
                transition->posY = -561;
                transition->posZ = -2304;
                transition->angle = 1024;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            *playerFlags |= ENTITY_VISIBLE;
            /* -1 clears the pending voice clip seek. */
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800F203C */
EventStep g_stage39Event68Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
