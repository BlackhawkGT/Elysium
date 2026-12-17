#include "main_disc.h"
#include "scene_event_return_spots.h"
#include "area_transition_views.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "townsperson.h"
#include "world_functions.h"
#include "player_functions.h"
#include "player_struct.h"
#include "scene_functions.h"
#include "player_views.h"
#include "forbidden_island_event_29.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800FAB58 */
void ForbiddenIslandEvent29_ReturnAndFinish(EventScene *scene)
{
    uint8_t *playerFlags = &g_playerFlags;
    AreaTransition *transition = &g_areaTransition;
    union {
        TransitionSpot spot;
        uint32_t words[2];
    } destination;
    destination.spot = g_forbiddenIslandEvent29ReturnSpot;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x1c;
                transition->area = 0;
                AREA_TRANSITION_DATA(transition)->position.words[0] = destination.words[0];
                AREA_TRANSITION_DATA(transition)->position.words[1] = destination.words[1];
                transition->fadeIn = 0xff;
                transition->fadeOut = 10;
                scene->phase++;
            }
            break;
        case 2:
            if (g_areaTransition.state == 0) {
                RestoreSceneControlLock();
                *playerFlags |= ENTITY_VISIBLE;
                /* -1 clears the pending voice clip seek. */
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
            break;
    }
}

/* 0x800FACE0 */
void ForbiddenIslandEvent29_SkipToNextCue(void)
{
    AdvanceEventSceneCue(1);
}

/* 0x800FA9BC */
void ForbiddenIslandEvent29_FadeToWhiteAndStart(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->flags |= EVENT_NEVER_SKIP;
            StartScreenFade(FADE_OUT_TO_WHITE, 0);
            scene->phase++;
            break;
        case 1:
            playerBusy = TryStartPlayerEvent();
            if (playerBusy == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(0xefe, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                PLAYER_DATA(player)->acceleration.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->acceleration.vector.words.xy = 0;
                BeginEventSceneTimeline(g_forbiddenIslandEvent29CameraScript, g_forbiddenIslandEvent29Timeline);
                AdvanceEventSceneTimeline();
                EVENT_START_STEP(scene, 1);
                return;
            }
            break;
    }
}

/* 0x800FD188 */
SceneWord g_forbiddenIslandEvent29CameraScript[2] = {
    SCENE_AT_CUE(1, 0),
    SCENE_END,
};

/* JP 0x800FD190; US 0x800FD1B4 */
EventStep g_forbiddenIslandEvent29Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, ForbiddenIslandEvent29_SkipToNextCue),
    EVENT_END,
};
